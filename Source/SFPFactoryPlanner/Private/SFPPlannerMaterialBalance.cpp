#include "SFPVariablePower.h"
#include "SFPPlannerSolver.h"
#include "SFPMaterialBalance.h"
#include "SFPNonlinearDemand.h"
#include "SFPNumberFormatting.h"

bool FSFPPlannerSolver::BalanceMaterials(FSFPPlanResult& Result, const TMap<FString, double>* AutomaticLimits) const
{
    if (Result.Warnings.ContainsByPredicate([](const FString& W) { return W.StartsWith(TEXT("Plan bei ")); }))
    {
        Result.ErrorMessage = TEXT("Produktionskette unvollständig: Rechenlimit erreicht. Ziele verkleinern oder Rezeptwahl anpassen.");
        return false;
    }
    struct FPool
    {
        FSFPPlanEdge Example;
        TMap<int32, double> Supply;
        TMap<int32, double> Demand;
    };
    TMap<FString, FPool> Pools;
    TArray<FSFPPlanEdge> Preserved;
    TMap<int32, int32> VariableByNode;
    TArray<int32> NodesByVariable;
    for (const FSFPPlanNode& Node : Result.Nodes)
    {
        const bool bRecipeMachine = Node.Type == ESFPPlanNodeType::Machine
            && Recipes.ContainsByPredicate([&](const FSFPPlannerRecipe& R) { return R.ClassPath == Node.RecipeClassPath; });
        if (bRecipeMachine || Node.Type == ESFPPlanNodeType::Source || Node.Type == ESFPPlanNodeType::Cycle)
        {
            VariableByNode.Add(Node.Id, NodesByVariable.Num());
            NodesByVariable.Add(Node.Id);
        }
    }
    if (NodesByVariable.IsEmpty()) return true;
    for (const FSFPPlanEdge& Edge : Result.Edges)
    {
        if (Edge.Form != TEXT("solid") && Edge.Form != TEXT("liquid") && Edge.Form != TEXT("gas"))
        {
            Preserved.Add(Edge);
            continue;
        }
        // Raw node-to-miner input must not be replaced by the miner's own output.
        const FString Key = Edge.TransportKind == TEXT("resource_node")
            ? FString::Printf(TEXT("raw:%d:%s"), Edge.TargetNodeId, *Edge.ItemClassPath)
            : Edge.ItemClassPath;
        FPool& Pool = Pools.FindOrAdd(Key);
        Pool.Example = Edge;
        Pool.Supply.FindOrAdd(Edge.SourceNodeId) += Edge.RatePerMinute;
        if (Result.Nodes[Edge.TargetNodeId].Type != ESFPPlanNodeType::Byproduct)
            Pool.Demand.FindOrAdd(Edge.TargetNodeId) += Edge.RatePerMinute;
    }
    TArray<FString> Keys;
    Pools.GetKeys(Keys);
    Keys.Sort();
    const int32 N = NodesByVariable.Num();
    SFPMaterialBalance::Matrix Net(Keys.Num(), SFPMaterialBalance::Vector(N, 0));
    SFPMaterialBalance::Vector Demand(Keys.Num(), 0), External(N, 0), Activity(N, 1), Scale;
    for (int32 J = 0; J < N; ++J)
    {
        const FSFPPlanNode& Node = Result.Nodes[NodesByVariable[J]];
        Activity[J] = FMath::Max(0.001, Node.MachineCount);
    }
    for (int32 I = 0; I < Keys.Num(); ++I)
    {
        const FPool& Pool = Pools[Keys[I]];
        for (const auto& Pair : Pool.Supply)
        {
            if (const int32* J = VariableByNode.Find(Pair.Key))
            {
                Net[I][*J] += Pair.Value;
                const auto Type = Result.Nodes[Pair.Key].Type;
                if (Type == ESFPPlanNodeType::Source || Type == ESFPPlanNodeType::Cycle)
                    {
                    const FSFPPlanNode& Source = Result.Nodes[Pair.Key];
                    // Breeding startup stock is not an unlimited ongoing source.
                    // Prefer food-driven parent replacement to importing animals.
                    const bool bSlugFeedback = Type == ESFPPlanNodeType::Cycle
                        && Recipes.ContainsByPredicate([&](const FSFPPlannerRecipe& R)
                        { return R.ClassPath.StartsWith(TEXT("KAPI.SlugHatch|"))
                            && R.Products.ContainsByPredicate([&](const FSFPPlannerItemRate& P)
                            { return P.ClassPath == Source.ClassPath; }); });
                    External[*J] += Pair.Value * FMath::Max(bSlugFeedback ? 1000000.0 : 0.001, Source.SourceCostMultiplier);
                }
            }
            else Demand[I] -= Pair.Value;
        }
        for (const auto& Pair : Pool.Demand)
        {
            if (const int32* J = VariableByNode.Find(Pair.Key)) Net[I][*J] -= Pair.Value;
            else Demand[I] += Pair.Value;
        }
    }
    // Sum external withdrawals per supplied item, including all shared consumers.
    // Net*x >= Demand encodes -withdrawal >= -capacity without changing coproduct balance.
    for (const auto& Limit : Result.SuppliedInputRates)
    {
        if (!Result.bEnforceSupplyLimits && !Result.SupplementedInputPaths.Contains(Limit.Key)) continue;
        SFPMaterialBalance::Vector Row(N, 0);
        for (int32 J = 0; J < N; ++J)
        {
            const FSFPPlanNode& Node = Result.Nodes[NodesByVariable[J]];
            if ((Node.Type == ESFPPlanNodeType::Source || Node.Type == ESFPPlanNodeType::Cycle)
                && Node.ClassPath == Limit.Key) Row[J] = -Node.RatePerMinute;
        }
        Net.push_back(Row); Demand.push_back(-Limit.Value);
    }
    // Mixed resource selections impose the configured deposit-count/clock
    // upper bound. Their deliberately expensive fallback source is therefore
    // used only after every configured extraction group reaches its limit.
    for (int32 J = 0; J < N; ++J)
    {
        const FSFPPlanNode& Node = Result.Nodes[NodesByVariable[J]];
        if (Node.Type != ESFPPlanNodeType::Machine || Node.MachineCount <= KINDA_SMALL_NUMBER)
        {
            continue;
        }
        if (Node.MaximumMachineCount > KINDA_SMALL_NUMBER)
        {
            SFPMaterialBalance::Vector Row(N, 0);
            Row[J] = -Node.MachineCount;
            Net.push_back(Row);
            Demand.push_back(-Node.MaximumMachineCount);
        }
    }
    // An automatic coproduct alternative may cover the existing primary demand,
    // but must not be expanded solely to manufacture its secondary output.
    if (AutomaticLimits)
    for (const auto& Limit : *AutomaticLimits)
    {
        SFPMaterialBalance::Vector Row(N, 0);
        for (int32 J = 0; J < N; ++J)
        {
            const FSFPPlanNode& Node = Result.Nodes[NodesByVariable[J]];
            if (Node.Type != ESFPPlanNodeType::Machine || Node.RecipeClassPath != Limit.Key) continue;
            const FSFPPlannerRecipe* Recipe = Recipes.FindByPredicate([&](const FSFPPlannerRecipe& R) { return R.ClassPath == Limit.Key; });
            if (Recipe && !Recipe->Products.IsEmpty())
                Row[J] = -Node.MachineCount * Recipe->Products[0].RatePerMinute * Node.ProductionBoost;
        }
        Net.push_back(Row);
        Demand.push_back(-Limit.Value);
    }
    // Replace proportional seed fuel and operating-fluid demands with the
    // actual demand of the final clock distribution, solving all supply chains
    // together. Separate components support fuel that is also a recipe ingredient.
    struct FDynamicInput
    {
        int32 NodeId;
        FString Path;
        double Seed;
        double FluidPerMachine;
        const FSFPPlannerRecipe* Recipe;
        bool bFuel;
    };
    TArray<FDynamicInput> DynamicInputs;
    TSet<int32> DynamicNodes;
    for (const FSFPPlanNode& Node : Result.Nodes)
    {
        const FSFPPlannerRecipe* Recipe = Recipes.FindByPredicate([&](const FSFPPlannerRecipe& R) { return R.ClassPath == Node.RecipeClassPath; });
        if (!Recipe) continue;
        if (Recipe->FluidRatePerMinute > 0 && Recipe->Ingredients.Num() > 1)
            DynamicInputs.Add({Node.Id, Recipe->Ingredients[1].ClassPath,
                Recipe->Ingredients[1].RatePerMinute * Node.MachineCount, Recipe->FluidRatePerMinute, Recipe, false});
        if (Node.bFuelPowered)
        {
            if (Node.FuelClassPath.IsEmpty() || Node.FuelEnergyValueMJ <= 0)
            {
                Result.bSuccess=false;
                Result.ErrorMessage=TEXT("Brennstoffbilanz: gültiger Brennstoff mit Energiewert fehlt.");
                return false;
            }
            DynamicInputs.Add({Node.Id, Node.FuelClassPath, Node.SeedFuelRatePerMinute, 0, Recipe, true});
        }
    }
    auto DynamicNet=Net;
    for (const FDynamicInput& Input : DynamicInputs)
    {
        const int32 I=Keys.IndexOfByKey(Input.Path);
        const int32* J=VariableByNode.Find(Input.NodeId);
        if (I==INDEX_NONE || !J || !Pools[Input.Path].Demand.Contains(Input.NodeId))
        {
            Result.bSuccess=false;
            Result.ErrorMessage=TEXT("Brennstoff-/Betriebsflüssigkeitsbilanz: Versorgungspfad fehlt.");
            return false;
        }
        DynamicNet[I][*J] += Input.Seed;
        DynamicNodes.Add(Input.NodeId);
    }
    // Start from the material-only lower bound; seed overestimates must not
    // make an otherwise feasible supply-limited plan fail before iteration.
    if (!SFPMaterialBalance::Solve(DynamicNet, Demand, External, Activity, Scale))
    {
        Result.ErrorMessage = TEXT("Materialbilanz nicht lösbar oder Rechenlimit erreicht. Plan nicht als versorgt verwenden.");
        Result.bSuccess = false;
        return false;
    }
    SFPNonlinearDemand::Vector DynamicDemand;
    const bool Stable=SFPNonlinearDemand::Converge(Scale,DynamicDemand,
        [&](const SFPNonlinearDemand::Vector& Rates, SFPNonlinearDemand::Vector& Actual)
        {
            Actual.clear();
            for (const FDynamicInput& Input : DynamicInputs)
            {
                const FSFPPlanNode& Node=Result.Nodes[Input.NodeId];
                const double Count=Node.MachineCount*Rates[VariableByNode[Input.NodeId]];
                const auto Clocking=SFPVariablePower::ClockedPowerConfigured(Input.Recipe->BasePowerMW,Count,
                    FMath::Max(0.001,Node.ConfiguredClockPercent/100.0),Input.Recipe->PowerExponent,
                    Node.ProductionBoost,Input.Recipe->MachineConfig.ProductionBoostPowerExponent,
                    Node.bBalanceClocks && Input.Recipe->MachineConfig.bCanChangePotential,Input.Recipe->MachineConfig.MinPotential);
                Actual.push_back(Input.bFuel
                    ? SFPNonlinearDemand::FuelRate(Clocking.Power,Node.FuelEnergyValueMJ,Node.FuelForm==TEXT("liquid") || Node.FuelForm==TEXT("gas"))
                    : (Count>1e-8 ? Clocking.BuiltMachines*Input.FluidPerMachine : 0.0));
            }
            return true;
        },
        [&](const SFPNonlinearDemand::Vector& Required, SFPNonlinearDemand::Vector& Rates)
        {
            auto AdjustedDemand=Demand;
            for(int32 K=0; K<DynamicInputs.Num(); ++K)
                AdjustedDemand[Keys.IndexOfByKey(DynamicInputs[K].Path)] += Required[K];
            return SFPMaterialBalance::Solve(DynamicNet,AdjustedDemand,External,Activity,Rates);
        });
    if (!Stable)
    {
        Result.bSuccess=false;
        Result.ErrorMessage=TEXT("Brennstoff-/Betriebsflüssigkeitsbilanz konvergiert nicht. Rezeptwahl, Takt oder Ziele anpassen.");
        return false;
    }
    // LP objective tolerances can leave a microscopic external fallback beside
    // a real supplier. Remove only relative numerical dust, never a sole source
    // or a genuinely small production line. The conservation check below still
    // rejects any material deficit outside its existing tolerance.
    for (int32 J = 0; J < N; ++J)
    {
        const FSFPPlanNode& Node = Result.Nodes[NodesByVariable[J]];
        if (Node.Type != ESFPPlanNodeType::Source && Node.Type != ESFPPlanNodeType::Cycle) continue;
        const bool bRaw = Result.Edges.ContainsByPredicate([&](const FSFPPlanEdge& E)
        { return E.SourceNodeId == Node.Id && E.TransportKind == TEXT("resource_node"); });
        if (bRaw) continue;
        for (const FString& Key : Keys)
        {
            const FPool& Pool = Pools[Key];
            const double* Original = Pool.Supply.Find(Node.Id);
            if (!Original) continue;
            double OtherSupply = 0;
            for (const auto& Source : Pool.Supply)
            {
                if (Source.Key == Node.Id) continue;
                const int32* K = VariableByNode.Find(Source.Key);
                OtherSupply += Source.Value * (K ? Scale[*K] : 1.0);
            }
            if (OtherSupply > 0 && *Original * Scale[J] <= OtherSupply * 1e-8) Scale[J] = 0;
        }
    }
    auto ConsumerDemand = [&](const FString& Key, int32 Id, double Original) -> double
    {
        const int32* J = VariableByNode.Find(Id);
        const double Factor=J ? Scale[*J] : 1.0;
        double Need=Original*Factor;
        for(int32 K=0; K<DynamicInputs.Num(); ++K)
        {
            const auto& Input=DynamicInputs[K];
            if(Input.NodeId==Id && Input.Path==Key) Need+=DynamicDemand[K]-Input.Seed*Factor;
        }
        return FMath::Max(0.0,Need);
    };
    // A floating-point fallback can also be a complete recipe branch. Remove
    // only sub-0.001%-clock machines whose every output is already covered by
    // another supplier within relative float precision. A sole tiny producer
    // and any independently needed coproduct must survive.
    for (int32 J = 0; J < N; ++J)
    {
        const FSFPPlanNode& Node = Result.Nodes[NodesByVariable[J]];
        if (Node.Type != ESFPPlanNodeType::Machine || Scale[J] <= 0
            || Node.MachineCount * Scale[J] >= 1e-5 || DynamicNodes.Contains(Node.Id)) continue;
        bool bHasOutput = false;
        bool bRedundant = true;
        for (const FString& Key : Keys)
        {
            const FPool& Pool = Pools[Key];
            const double* Original = Pool.Supply.Find(Node.Id);
            if (!Original || *Original <= 0) continue;
            bHasOutput = true;
            double OtherSupply = 0;
            double Required = 0;
            for (const auto& Source : Pool.Supply)
            {
                if (Source.Key == Node.Id) continue;
                const int32* K = VariableByNode.Find(Source.Key);
                OtherSupply += Source.Value * (K ? Scale[*K] : 1.0);
            }
            for (const auto& Consumer : Pool.Demand)
            {
                if (Consumer.Key != Node.Id) Required += ConsumerDemand(Key, Consumer.Key, Consumer.Value);
            }
            if (Required <= 0) continue; // unused coproduct is not a requirement
            const double Tolerance = OtherSupply * 2e-7;
            if (OtherSupply <= 0 || *Original * Scale[J] > Tolerance
                || Required - OtherSupply > Tolerance) { bRedundant = false; break; }
        }
        if (bHasOutput && bRedundant) Scale[J] = 0;
    }
    auto NodeScale = [&](int32 Id) -> double
    {
        const int32* J = VariableByNode.Find(Id);
        return J ? Scale[*J] : 1.0;
    };
    TArray<FSFPPlanEdge> Balanced = Preserved;
    // Keep metadata and node IDs until power planning has finished using them.
    for (FSFPPlanNode& Node : Result.Nodes)
        if (Node.Type == ESFPPlanNodeType::Byproduct) Node.RatePerMinute = 0;
    auto Connect = [&](const FPool& Pool, int32 From, int32 To, double Rate)
    {
        if (Rate <= 1e-8) return;
        FSFPPlanEdge Edge;
        Edge.SourceNodeId = From;
        Edge.TargetNodeId = To;
        Edge.ItemName = Pool.Example.ItemName;
        Edge.ItemClassPath = Pool.Example.ItemClassPath;
        Edge.Form = Pool.Example.Form;
        Edge.RatePerMinute = Rate;
        if (Pool.Example.TransportKind == TEXT("resource_node"))
        {
            Edge.bLocalRoutingLink = true;
            Edge.TransportKind = TEXT("resource_node");
            Edge.TransportLabel = TEXT("Direkt am Rohstoffknoten");
        }
        else AddTransportAdvice(Edge, Result);
        Balanced.Add(MoveTemp(Edge));
    };
    for (const FString& Key : Keys)
    {
        const FPool& Pool = Pools[Key];
        TArray<int32> Sources, Consumers;
        Pool.Supply.GetKeys(Sources);
        Pool.Demand.GetKeys(Consumers);
        Sources.Sort(); Consumers.Sort();
        TMap<int32, double> Remaining;
        for (int32 Id : Sources) Remaining.Add(Id, Pool.Supply[Id] * NodeScale(Id));
        for (int32 Consumer : Consumers)
        {
            double Need = ConsumerDemand(Key, Consumer, Pool.Demand[Consumer]);
            for (int32 Source : Sources)
            {
                const double Used = FMath::Min(Need, Remaining[Source]);
                Connect(Pool, Source, Consumer, Used);
                Need -= Used;
                Remaining[Source] -= Used;
            }
            if (Need > 1e-5 * FMath::Max(1.0, ConsumerDemand(Key, Consumer, Pool.Demand[Consumer])))
            {
                Result.ErrorMessage = TEXT("Materialbilanz: verbleibender ungedeckter Bedarf; Berechnung abgebrochen.");
                return false;
            }
        }
        double Surplus = 0;
        for (int32 Id : Sources) Surplus += Remaining[Id];
        if (Surplus > 1e-6)
        {
            FSFPPlanNode Waste;
            Waste.Id = Result.Nodes.Num();
            Waste.Type = ESFPPlanNodeType::Byproduct;
            Waste.Title = Pool.Example.ItemName;
            Waste.ClassPath = Pool.Example.ItemClassPath;
            Waste.RatePerMinute = Surplus;
            Waste.Detail = FString::Printf(TEXT("Lagereingang Nebenprodukt: %s/min"), *FSFPNumberFormatting::Decimal(Surplus));
            const int32 Id = Result.Nodes.Add(MoveTemp(Waste));
            for (int32 Source : Sources) Connect(Pool, Source, Id, Remaining[Source]);
        }
    }
    for (int32 J = 0; J < N; ++J)
    {
        FSFPPlanNode& Node = Result.Nodes[NodesByVariable[J]];
        const double Factor = Scale[J];
        if (Node.Type == ESFPPlanNodeType::Machine)
        {
            Result.TotalEquivalentMachines += Node.MachineCount * (Factor - 1.0);
            if (!Node.bFuelPowered) Result.TotalBasePowerMW += Node.PowerMW * (Factor - 1.0);
        }
        Node.RatePerMinute *= Factor;
        Node.MachineCount *= Factor;
        const double RoundedCount = std::round(Node.MachineCount);
        if (RoundedCount > 0.0 && FMath::Abs(Node.MachineCount - RoundedCount) < 1e-7) Node.MachineCount = RoundedCount;
        Node.PowerMW *= Factor;
        if (Node.Type == ESFPPlanNodeType::Machine)
        {
            const FSFPPlannerRecipe* Recipe = Recipes.FindByPredicate([&](const FSFPPlannerRecipe& R) { return R.ClassPath == Node.RecipeClassPath; });
            if (Recipe == nullptr) continue;
            Node.AlternativeMaxClockPercent = Recipe->MachineConfig.bCanChangePotential
                && Recipe->MachineConfig.bRuntimeMaxPotentialKnown ? Recipe->MachineConfig.MaxPotential * 100.0 : 0.0;
            const double LinearPower = Node.PowerMW;
            const double ConfiguredClock = FMath::Max(0.001, Node.ConfiguredClockPercent / 100.0);
            const SFPVariablePower::ConfiguredClocking Clocking = SFPVariablePower::ClockedPowerConfigured(
                Recipe->BasePowerMW,
                Node.MachineCount,
                ConfiguredClock,
                Recipe->PowerExponent,
                Node.ProductionBoost,
                Recipe->MachineConfig.ProductionBoostPowerExponent,
                Node.bBalanceClocks && Recipe->MachineConfig.bCanChangePotential, Recipe->MachineConfig.MinPotential);
            Node.BalancedClockPercent = Clocking.BalancedClock * 100.0;
            Node.PowerMW = Clocking.Power;
            if (Node.bFuelPowered)
            {
                Node.FuelRatePerMinute=SFPNonlinearDemand::FuelRate(Node.PowerMW,Node.FuelEnergyValueMJ,
                    Node.FuelForm==TEXT("liquid") || Node.FuelForm==TEXT("gas"));
                Node.SeedFuelRatePerMinute=Node.FuelRatePerMinute;
            }
            Node.BuiltMachineCount = FMath::Max(1, Clocking.BuiltMachines);
            Node.FullClockMachineCount = FMath::Max(0, Clocking.FullClockMachines);
            Node.PartialClockPercent = FMath::Max(0.0, Clocking.PartialClock * 100.0);
            if (Node.PartialClockPercent > 0 && Node.PartialClockPercent < Recipe->MachineConfig.MinPotential*100.0-1e-6)
                Result.Warnings.AddUnique(FString::Printf(TEXT("%s: %s%% liegt unter dem Mindesttakt %s%%. Nicht kontinuierlich exakt einstellbar; Mindesttakt mit Puffer oder zeitweisen Betrieb verwenden."),
                    *Node.Title,*FSFPNumberFormatting::Decimal(Node.PartialClockPercent,3),*FSFPNumberFormatting::Decimal(Recipe->MachineConfig.MinPotential*100.0,3)));
            if (!Node.bFuelPowered)
            {
                Result.TotalBasePowerMW += Node.PowerMW - LinearPower;
            }
            const FString ClockingText = Node.BalancedClockPercent > 0.0
                ? FString::Printf(TEXT("%d × %s%%"), Node.BuiltMachineCount,
                    *FSFPNumberFormatting::Decimal(Node.BalancedClockPercent, 3))
                : Node.PartialClockPercent > 0.05
                ? Node.FullClockMachineCount > 0
                    ? FString::Printf(TEXT("%d × %s%% + 1 × %s%%"),
                        Node.FullClockMachineCount,
                        *FSFPNumberFormatting::Decimal(Node.ConfiguredClockPercent, 1),
                        *FSFPNumberFormatting::Decimal(Node.PartialClockPercent, 1))
                    : FString::Printf(TEXT("1 × %s%%"), *FSFPNumberFormatting::Decimal(Node.PartialClockPercent, 1))
                : FString::Printf(TEXT("%d × %s%%"),
                    Node.BuiltMachineCount,
                    *FSFPNumberFormatting::Decimal(Node.ConfiguredClockPercent, 1));
            const FString LimitLine = Node.MaximumMachineCount > KINDA_SMALL_NUMBER
                ? FString::Printf(TEXT("\nGemischte Vorkommen: höchstens %s Maschinenäquivalente"),
                    *FSFPNumberFormatting::Decimal(Node.MaximumMachineCount, 2))
                : FString();
            Node.Detail = FString::Printf(TEXT("%s\n%s\n%d Maschinen gebaut | %s%s\n%s bei geplanter Taktung: %s MW"),
                *Recipe->DisplayName,
                *Recipe->ConfigurationDetail,
                Node.BuiltMachineCount,
                *ClockingText,
                *LimitLine,
                Node.bFuelPowered ? TEXT("Brennleistung") : TEXT("Strombedarf"),
                *FSFPNumberFormatting::Decimal(Node.PowerMW, 2));
            if (Node.bFuelPowered)
                Node.Detail += FString::Printf(TEXT("\n%s: %s/min"),*Node.FuelDisplayName,*FSFPNumberFormatting::Decimal(Node.FuelRatePerMinute,3));
            if (Node.bOverrideProductionBoost)
                Node.Detail += FString::Printf(TEXT("\nBoost x%s (manual)"), *FSFPNumberFormatting::Decimal(Node.ProductionBoost, 3));
        }
        else if (Node.Type == ESFPPlanNodeType::Source || Node.Type == ESFPPlanNodeType::Cycle)
        {
            const bool bRaw = Balanced.ContainsByPredicate([&](const FSFPPlanEdge& E) { return E.SourceNodeId == Node.Id && E.TransportKind == TEXT("resource_node"); });
			int32 UsedSourceCount = 0;
			if (bRaw && Node.MaximumMachineCount > KINDA_SMALL_NUMBER)
			{
				if (const FSFPPlanEdge* RawEdge = Balanced.FindByPredicate([&](const FSFPPlanEdge& Edge)
				{
					return Edge.SourceNodeId == Node.Id && Edge.TransportKind == TEXT("resource_node");
				}))
				{
					if (Result.Nodes.IsValidIndex(RawEdge->TargetNodeId))
						UsedSourceCount = Result.Nodes[RawEdge->TargetNodeId].BuiltMachineCount;
				}
			}
            Node.Detail = bRaw && Node.MaximumMachineCount > KINDA_SMALL_NUMBER
				? FString::Printf(TEXT("Gemischte Vorkommen: %d von %d genutzt | Rohstoffabbau: %s/min"),
					UsedSourceCount,
                    FMath::RoundToInt(Node.MaximumMachineCount),
                    *FSFPNumberFormatting::Decimal(Node.RatePerMinute))
                : bRaw
                ? FString::Printf(TEXT("Rohstoffabbau: %s/min"), *FSFPNumberFormatting::Decimal(Node.RatePerMinute))
                : FString::Printf(TEXT("Externe Zufuhr erforderlich: %s/min"), *FSFPNumberFormatting::Decimal(Node.RatePerMinute));
        }
    }
    Result.Edges = MoveTemp(Balanced);
    Result.Warnings.RemoveAll([](const FString& Warning)
    {
        return (Warning.StartsWith(TEXT("Kreislauf bei ")) && Warning.Contains(TEXT("wurde begrenzt")))
            || (Warning.StartsWith(TEXT("Für ")) && Warning.Contains(TEXT("blieb nur eine zyklische Rezeptkette")));
    });
    for (const FSFPPlanNode& Node : Result.Nodes)
        if (Node.Type == ESFPPlanNodeType::Cycle && Node.RatePerMinute > 1e-6)
            Result.Warnings.AddUnique(FString::Printf(TEXT("Rückführung deckt nicht den gesamten Bedarf: %s, %s/min externe Zufuhr erforderlich."),
                *Node.Title, *FSFPNumberFormatting::Decimal(Node.RatePerMinute)));
    // A directed cycle is a steady-state return path, not proof of cold start.
    TArray<int32> InDegree;
    InDegree.Init(0, Result.Nodes.Num());
    for (const FSFPPlanEdge& E : Result.Edges) if (E.RatePerMinute > 1e-8) ++InDegree[E.TargetNodeId];
    TArray<int32> Queue;
    for (int32 I = 0; I < InDegree.Num(); ++I) if (InDegree[I] == 0) Queue.Add(I);
    for (int32 I = 0; I < Queue.Num(); ++I)
        for (const FSFPPlanEdge& E : Result.Edges)
            if (E.RatePerMinute > 1e-8 && E.SourceNodeId == Queue[I] && --InDegree[E.TargetNodeId] == 0) Queue.Add(E.TargetNodeId);
    if (Queue.Num() < Result.Nodes.Num())
        Result.Warnings.AddUnique(TEXT("Rückführung bilanziert. Zum Anfahren können Startmaterial, Puffer und geregelte Rücklaufzufuhr erforderlich sein."));
    return true;
}

void FSFPPlannerSolver::CompactMaterialGraph(FSFPPlanResult& Result) const
{
    TSet<int32> Used;
    for (const FSFPPlanEdge& E : Result.Edges) if (E.RatePerMinute > 1e-8) { Used.Add(E.SourceNodeId); Used.Add(E.TargetNodeId); }
    TMap<int32, int32> Remap;
    TArray<FSFPPlanNode> Nodes;
    for (FSFPPlanNode& Node : Result.Nodes)
    {
        if (!Used.Contains(Node.Id) && Node.Type != ESFPPlanNodeType::Target) continue;
        Remap.Add(Node.Id, Nodes.Num());
        Node.Id = Nodes.Num();
        Nodes.Add(MoveTemp(Node));
    }
    Result.Edges.RemoveAll([](const FSFPPlanEdge& E) { return E.RatePerMinute <= 1e-8; });
    for (FSFPPlanEdge& E : Result.Edges) { E.SourceNodeId = Remap[E.SourceNodeId]; E.TargetNodeId = Remap[E.TargetNodeId]; }
    Result.Nodes = MoveTemp(Nodes);
}
