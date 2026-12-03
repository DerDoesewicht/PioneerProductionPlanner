#include "SFPPlannerSolver.h"
#include "SFPByproductMath.h"
#include "SFPPowerInputCapacity.h"
#include "SFPNumberFormatting.h"
#include "SFPLocalization.h"
#include "Resources/FGItemDescriptor.h"

namespace
{
FString BText(const TCHAR* De, const TCHAR* En) { return SFPLocalization::Select(De, En); }
TMap<FString, double> SurplusOf(const FSFPPlanResult& Plan)
{
    TSet<int32> Sinks;
    for (const auto& N : Plan.Nodes) if (N.Type == ESFPPlanNodeType::Byproduct) Sinks.Add(N.Id);
    TMap<FString, double> Result;
    for (const auto& E : Plan.Edges)
        if (Sinks.Contains(E.TargetNodeId) && FMath::IsFinite(E.RatePerMinute) && E.RatePerMinute > 1e-8)
            Result.FindOrAdd(E.ItemClassPath) += E.RatePerMinute;
    return Result;
}
}

TArray<FSFPByproductSuggestion> FSFPPlannerSolver::SuggestByproducts(const FSFPPlanResult& Base) const
{
    TArray<FSFPByproductSuggestion> Result;
    if (!Base.bSuccess) return Result;
    const auto Surplus = SurplusOf(Base);
    for (const auto& R : Recipes)
    {
        if (!R.bAvailable || !R.MachineClass || R.bDirectResourceExtraction || R.Products.IsEmpty()) continue;
        TMap<FString, FSFPPlannerItemRate> Inputs;
        bool Invalid = false;
        for (const auto& I : R.Ingredients)
        {
            if (!FMath::IsFinite(I.RatePerMinute) || I.RatePerMinute <= 1e-8) { Invalid = true; break; }
            auto* Existing = Inputs.Find(I.ClassPath);
            if (Existing) Existing->RatePerMinute += I.RatePerMinute; else Inputs.Add(I.ClassPath, I);
        }
        // Recycling loops and catalyst returns need a separate startup-stock model.
        for (const auto& P : R.Products)
            if (Inputs.Contains(P.ClassPath) || !FMath::IsFinite(P.RatePerMinute) || P.RatePerMinute <= 1e-8) Invalid = true;
        if (Invalid) continue;
        std::map<int, double> Rates, Stock;
        int Index = 0;
        for (const auto& I : Inputs)
        {
            Rates[Index] = I.Value.RatePerMinute;
            if (const double* Available = Surplus.Find(I.Key)) Stock[Index] = *Available;
            ++Index;
        }
        const double Scale = SFPByproductMath::Scale(Rates, Stock);
        if (Scale <= 0 || !FMath::IsFinite(Scale * R.Products[0].RatePerMinute)
            || Scale * R.Products[0].RatePerMinute > 1000000.) continue;
        FSFPByproductSuggestion S;
        S.RecipePath = R.ClassPath; S.RecipeName = R.DisplayName;
        const auto& P = R.Products[0];
        S.Target.ItemClass = P.ItemClass; S.Target.ItemClassPath = P.ClassPath;
        S.Target.DisplayName = P.DisplayName; S.Target.Form = P.Form;
        S.Target.RatePerMinute = Scale * P.RatePerMinute;
        for (const auto& I : Inputs)
        {
            auto Item = I.Value; Item.RatePerMinute *= Scale; S.Inputs.Add(Item);
            if (!Surplus.Contains(I.Key)) ++S.AdditionalInputKinds;
        }
        for (auto Product : R.Products) { Product.RatePerMinute *= Scale; S.Outputs.Add(Product); }
        Result.Add(MoveTemp(S));
    }
    Result.Sort([](const FSFPByproductSuggestion& A, const FSFPByproductSuggestion& B)
    {
        if (A.AdditionalInputKinds != B.AdditionalInputKinds) return A.AdditionalInputKinds < B.AdditionalInputKinds;
        return A.RecipePath < B.RecipePath;
    });
    return Result;
}

bool FSFPPlannerSolver::PreviewByproduct(const FSFPPlanResult& Base,
    const FSFPByproductSuggestion& Suggestion, FSFPPlanResult& Extension, FString& Error) const
{
    // Re-resolve against the current plan/catalog, never trust stale UI rates.
    const auto Current = SuggestByproducts(Base);
    const auto* S = Current.FindByPredicate([&](const FSFPByproductSuggestion& V) { return V.RecipePath == Suggestion.RecipePath; });
    if (!S) { Error = BText(TEXT("Dieser Vorschlag ist nicht mehr verfügbar."), TEXT("This suggestion is no longer available.")); return false; }
    auto Overrides = Base.RecipeOverrides;
    Overrides.Add(S->Target.ItemClassPath, S->RecipePath);
    TArray<FSFPPlanTarget> Targets; Targets.Add(S->Target);
    auto Supplies = SurplusOf(Base);
    // The selected output must be manufactured, not short-circuited to an existing surplus source.
    Supplies.Remove(S->Target.ItemClassPath);
    auto Evaluate = [&](double Rate)
    {
        Targets[0].RatePerMinute = Rate;
        FSFPPlanResult Trial = Solve(Targets, true, Overrides, Base.EstimatedConnectionLengthMeters,
            Base.SelectedConveyorClassPath, Base.SelectedConveyorLiftClassPath, Supplies, true,
            Base.MachineSettings, Base.ResourceSourceMixes, Base.SelectedPipelineClassPath);
        if (!Trial.bSuccess) { Error = SFPLocalization::Translate(Trial.ErrorMessage); return false; }
        if (Trial.bResourceSourceLimitsExceeded)
        { Error = BText(TEXT("Die zusätzlichen Rohstoffe überschreiten die eingestellten Grenzen."),
            TEXT("Additional resources exceed the configured limits.")); return false; }
        FSFPPlanResult Probe;
        if (!ApplyByproduct(Base, Trial, Probe, Error)) return false;
        Extension = MoveTemp(Trial);
        return true;
    };
    const bool Success = SFPByproductMath::FindFeasibleAmount(S->Target.RatePerMinute, Evaluate);
    if (Success) Error.Empty();
    return Success;
}

bool FSFPPlannerSolver::ApplyByproduct(const FSFPPlanResult& Base, const FSFPPlanResult& Extension,
    FSFPPlanResult& Combined, FString& Error) const
{
    using namespace SFPByproductMath;
    if (!Base.bSuccess || !Extension.bSuccess) return false;
    FSFPPlanResult Work = Base;
    int32 ProcessingGroup = 1;
    for (const auto& N : Base.Nodes) ProcessingGroup = FMath::Max(ProcessingGroup, N.ByproductGroup + 1);
    FString ProcessingSource;
    const auto AvailableSurplus = SurplusOf(Base);
    for (const auto& N : Extension.Nodes)
        if (N.Type == ESFPPlanNodeType::Source && AvailableSurplus.Contains(N.ClassPath) && N.RatePerMinute > 0)
        {
            if (!ProcessingSource.IsEmpty()) ProcessingSource += TEXT(" + ");
            ProcessingSource += N.Title;
        }
    TMap<int32, int32> ExtensionIds;
    int32 NextId = 0;
    for (const auto& N : Work.Nodes) NextId = FMath::Max(NextId, N.Id + 1);
    for (auto N : Extension.Nodes)
    {
        const int32 OldId = N.Id; N.Id = NextId++; ExtensionIds.Add(OldId, N.Id);
        N.ByproductGroup = ProcessingGroup; N.ByproductSourceName = ProcessingSource;
        Work.Nodes.Add(N);
    }
    TArray<FSFPPlanEdge> Templates = Base.Edges;
    for (auto E : Extension.Edges)
    { E.SourceNodeId = ExtensionIds[E.SourceNodeId]; E.TargetNodeId = ExtensionIds[E.TargetNodeId]; Templates.Add(E); }
    std::set<int> Routing, Sinks;
    for (const auto& N : Work.Nodes)
        if (N.Type == ESFPPlanNodeType::Splitter || N.Type == ESFPPlanNodeType::Merger) Routing.insert(N.Id);
    for (const auto& N : Base.Nodes) if (N.Type == ESFPPlanNodeType::Byproduct) Sinks.insert(N.Id);
    TMap<FString, int32> Items;
    std::vector<Link> BaseLinks, ExtraLinks;
    for (int32 I = 0; I < Templates.Num(); ++I)
    {
        const auto& E = Templates[I];
        if (!Items.Contains(E.ItemClassPath)) { const int32 Id = Items.Num(); Items.Add(E.ItemClassPath, Id); }
        Link L{E.SourceNodeId, E.TargetNodeId, Items[E.ItemClassPath], I, E.RatePerMinute};
        (I < Base.Edges.Num() ? BaseLinks : ExtraLinks).push_back(L);
    }
    std::vector<Link> FlatBase, FlatExtra;
    if (!Flatten(BaseLinks, Routing, FlatBase) || !Flatten(ExtraLinks, Routing, FlatExtra))
    { Error = BText(TEXT("Die Transportverbindungen konnten nicht sicher erweitert werden."), TEXT("Transport links could not be safely extended.")); return false; }
    const auto Surplus = SurplusOf(Base);
    bool Used = false;
    for (const auto& N : Extension.Nodes)
    {
        if (N.Type != ESFPPlanNodeType::Source || !Surplus.Contains(N.ClassPath)) continue;
        const int32* Item = Items.Find(N.ClassPath);
        if (!Item || !Consume(FlatBase, FlatExtra, Sinks, ExtensionIds[N.Id], *Item))
        { Error = BText(TEXT("Der Vorschlag benötigt mehr Nebenprodukt als verfügbar."), TEXT("The suggestion needs more by-product than is available.")); return false; }
        Used = true;
    }
    if (!Used)
    { Error = BText(TEXT("Dieser Vorschlag verbraucht keinen vorhandenen Überschuss."), TEXT("This suggestion does not consume existing surplus.")); return false; }
    Work.Edges.Reset();
    FlatBase.insert(FlatBase.end(), FlatExtra.begin(), FlatExtra.end());
    for (const auto& L : FlatBase)
    {
        if (L.Rate <= Epsilon) continue;
        auto E = Templates[L.Template]; E.SourceNodeId = L.From; E.TargetNodeId = L.To; E.RatePerMinute = L.Rate;
        E.bLocalRoutingLink = E.TransportKind == TEXT("resource_node") || E.TransportKind == TEXT("power");
        auto* Existing = Work.Edges.FindByPredicate([&](const FSFPPlanEdge& Old)
        { return Old.SourceNodeId == E.SourceNodeId && Old.TargetNodeId == E.TargetNodeId && Old.ItemClassPath == E.ItemClassPath; });
        if (Existing) Existing->RatePerMinute += E.RatePerMinute; else Work.Edges.Add(E);
    }
    // A separate solve must not spend the same capped deposit capacity twice.
    TMap<FString, double> UsedCapacity, CapacityLimits;
    for (const auto& N : Work.Nodes)
    {
        if (N.Type != ESFPPlanNodeType::Machine) continue;
        UsedCapacity.FindOrAdd(N.RecipeClassPath) += N.MachineCount;
        if (N.MaximumMachineCount > 0)
        {
            const double* Previous = CapacityLimits.Find(N.RecipeClassPath);
            CapacityLimits.Add(N.RecipeClassPath, Previous ? FMath::Min(*Previous, N.MaximumMachineCount) : N.MaximumMachineCount);
        }
    }
    for (const auto& Limit : CapacityLimits)
        if (UsedCapacity.FindRef(Limit.Key) > Limit.Value + 1e-6)
        { Error = BText(TEXT("Die Erweiterung überschreitet die gemeinsame Kapazität begrenzter Rohstoffquellen."),
            TEXT("The extension exceeds the combined capacity of limited resource sources.")); return false; }
    if (Base.bEnforceSupplyLimits)
    for (const auto& Limit : Base.SuppliedInputRates)
    {
        double UsedRate = 0, BaseRate = 0;
        for (const auto& N : Work.Nodes)
            if ((N.Type == ESFPPlanNodeType::Source || N.Type == ESFPPlanNodeType::Cycle) && N.ClassPath == Limit.Key)
                for (const auto& E : Work.Edges)
                    if (E.SourceNodeId == N.Id && E.ItemClassPath == Limit.Key) UsedRate += E.RatePerMinute;
        // The maximum-input search accepts small numerical residuals. Use the
        // same predicate here: an unchanged saturated input must remain valid.
        if (!SFPPowerInputCapacity::Fits(UsedRate, Limit.Value))
        {
            for (const auto& N : Base.Nodes)
                if ((N.Type == ESFPPlanNodeType::Source || N.Type == ESFPPlanNodeType::Cycle) && N.ClassPath == Limit.Key)
                    for (const auto& E : Base.Edges)
                        if (E.SourceNodeId == N.Id && E.ItemClassPath == Limit.Key) BaseRate += E.RatePerMinute;
            const auto* Supply = Base.Supplies.FindByPredicate([&](const FSFPPlanSupply& S) { return S.ItemClassPath == Limit.Key; });
            const auto* Edge = Work.Edges.FindByPredicate([&](const FSFPPlanEdge& E) { return E.ItemClassPath == Limit.Key; });
            const FString Name = Supply && !Supply->DisplayName.IsEmpty() ? Supply->DisplayName
                : Edge && !Edge->ItemName.IsEmpty() ? Edge->ItemName : Limit.Key;
            const FString Form = Supply ? Supply->Form : Edge ? Edge->Form : FString();
            const FString Unit = Form == TEXT("liquid") || Form == TEXT("gas") ? TEXT(" m³/min") : TEXT("/min");
            Error = BText(TEXT("Eingangslimit überschritten: "), TEXT("Input limit exceeded: ")) + Name
                + TEXT(". ") + BText(TEXT("Gesamtbedarf "), TEXT("Total demand ")) + FSFPNumberFormatting::Decimal(UsedRate, 6)
                + TEXT(" / ") + FSFPNumberFormatting::Decimal(Limit.Value, 6) + Unit
                + BText(TEXT("; bisher "), TEXT("; existing ")) + FSFPNumberFormatting::Decimal(BaseRate, 6) + Unit
                + BText(TEXT("; Erweiterung "), TEXT("; extension ")) + FSFPNumberFormatting::Decimal(FMath::Max(0.0, UsedRate - BaseRate), 6) + Unit
                + BText(TEXT("; vorher frei "), TEXT("; previously remaining ")) + FSFPNumberFormatting::Decimal(FMath::Max(0.0, Limit.Value - BaseRate), 6) + Unit + TEXT(".");
            return false;
        }
    }
    Work.Nodes.RemoveAll([&](const FSFPPlanNode& N) { return Routing.count(N.Id) != 0; });
    for (auto& N : Work.Nodes)
    {
        if (N.Type != ESFPPlanNodeType::Byproduct) continue;
        N.RatePerMinute = 0;
        for (const auto& E : Work.Edges) if (E.TargetNodeId == N.Id) N.RatePerMinute += E.RatePerMinute;
        N.Detail = FString::Printf(TEXT("Lagereingang Nebenprodukt: %s/min"), *FSFPNumberFormatting::Decimal(N.RatePerMinute));
    }
    CompactMaterialGraph(Work);
    Work.SplitterCount = Work.MergerCount = Work.ConveyorLineCount = Work.PipelineLineCount = 0;
    Work.EstimatedConveyorMeters = Work.EstimatedPipelineMeters = 0;
    for (auto& E : Work.Edges) if (E.TransportKind != TEXT("resource_node") && E.TransportKind != TEXT("power")) AddTransportAdvice(E, Work);
    BuildRoutingInfrastructure(Work);
    AddConstructionCosts(Work);
    Work.TotalBasePowerMW += Extension.TotalBasePowerMW;
    Work.TotalEquivalentMachines += Extension.TotalEquivalentMachines;
    Work.MaxDepth = FMath::Max(Base.MaxDepth, Extension.MaxDepth);
    if (Extension.bPowerProductionPlan)
    {
        Work.ByproductGrossPowerMW += Extension.GrossPowerMW;
        Work.ByproductGeneratorCount += Extension.BuiltGeneratorCount;
    }
    if (Work.bPowerProductionPlan)
    {
        Work.SelfConsumptionPowerMW += Extension.TotalBasePowerMW;
        const double PreviousNet = Work.NetPowerMW;
        if (Extension.bPowerProductionPlan) Work.GrossPowerMW += Extension.GrossPowerMW;
        Work.NetPowerMW = FMath::Max(0.0, Work.NetPowerMW
            + (Extension.bPowerProductionPlan ? Extension.NetPowerMW : -Extension.TotalBasePowerMW));
        Work.ReservePowerMW = FMath::Max(0.0, Work.NetPowerMW - Work.RequestedNetPowerMW);
        for (auto& E : Work.Edges)
            if (!Extension.bPowerProductionPlan && E.ItemClassPath == TEXT("SFP.ElectricPower"))
            {
                E.RatePerMinute = PreviousNet > 1e-8 ? E.RatePerMinute * Work.NetPowerMW / PreviousNet : 0;
                E.TransportLabel = FString::Printf(TEXT("Stromnetz: %s MW netto"), *FSFPNumberFormatting::Decimal(E.RatePerMinute, 2));
            }
        Work.bMaximumPowerPlan = false;
        Work.bMaximumPowerSearchCapped = false;
        if (Work.NetPowerMW + 1e-6 < Work.RequestedNetPowerMW)
            Work.Warnings.AddUnique(TEXT("Die zusätzliche Nebenprodukt-Verwertung unterschreitet das bisherige Nettoleistungsziel."));
    }
    for (const auto& W : Extension.Warnings) Work.Warnings.AddUnique(W);
    // Original targets stay unchanged: explicit recalculation creates a new base plan.
    // The expanded snapshot (nodes, edges, counts and progress) is saved normally.
    Work.Warnings.AddUnique(TEXT("Nebenprodukt-Verwertung ergänzt. Eine neue Berechnung ersetzt diese Erweiterung; gespeicherte Pläne behalten sie."));
    Combined = MoveTemp(Work);
    return true;
}

bool FSFPPlannerSolver::CanPowerByproduct(const FSFPByproductSuggestion& Suggestion) const
{
    for (const auto& Generator : PowerGenerators)
    {
        if (!Generator.IsValid() || !Generator->bAvailable || Generator->bVariableOutput || Generator->bModularPower) continue;
        for (const auto& Fuel : Generator->Fuels)
            if (Fuel.bAvailable && !Fuel.bFuelFree && Fuel.ClassPath == Suggestion.Target.ItemClassPath
                && Fuel.EnergyValueMJ > 0) return true;
    }
    return false;
}

bool FSFPPlannerSolver::PreviewByproductPower(const FSFPPlanResult& Base,
    const FSFPByproductSuggestion& Suggestion, FSFPPlanResult& Extension, FString& Error) const
{
    const auto Current = SuggestByproducts(Base);
    const auto* S = Current.FindByPredicate([&](const FSFPByproductSuggestion& V) { return V.RecipePath == Suggestion.RecipePath; });
    if (!S || !CanPowerByproduct(*S))
    { Error = BText(TEXT("Kein passender freigeschalteter Generator für dieses Produkt."), TEXT("No suitable unlocked generator for this product.")); return false; }

    FSFPPlanResult FuelPlan;
    if (!PreviewByproduct(Base, *S, FuelPlan, Error)) return false;
    FSFPPowerPlanRequest Request;
    Request.ReservePercent = 0; Request.bOnlyAvailable = true;
    Request.GeneratorClockPercent = 100;
    Request.FuelClassPath = S->Target.ItemClassPath;
    Request.SuppliedInputRates = SurplusOf(Base);
    Request.SuppliedInputRates.Remove(S->Target.ItemClassPath);
    Request.RecipeOverrides = Base.RecipeOverrides;
    Request.RecipeOverrides.Add(S->Target.ItemClassPath, S->RecipePath);
    Request.MachineSettings = Base.MachineSettings;
    Request.ResourceSourceMixes = Base.ResourceSourceMixes;
    Request.EstimatedConnectionLengthMeters = Base.EstimatedConnectionLengthMeters;
    Request.SelectedConveyorClassPath = Base.SelectedConveyorClassPath;
    Request.SelectedConveyorLiftClassPath = Base.SelectedConveyorLiftClassPath;
    Request.SelectedPipelineClassPath = Base.SelectedPipelineClassPath;
    bool Found = false;
    FString LastFailure;
    // Evaluate a bounded, deterministic set of supported generator variants.
    int32 Candidates = 0;
    for (const auto& Generator : PowerGenerators)
    {
        if (!Generator.IsValid() || !Generator->bAvailable || Generator->bVariableOutput || Generator->bModularPower) continue;
        const auto* Fuel = Generator->Fuels.FindByPredicate([&](const FSFPPowerFuelOption& F)
        { return F.bAvailable && !F.bFuelFree && F.ClassPath == S->Target.ItemClassPath && F.EnergyValueMJ > 0; });
        if (!Fuel) continue;
        if (++Candidates > 8) break;
        const bool Fluid = Fuel->Form == TEXT("liquid") || Fuel->Form == TEXT("gas");
        const double EnergyPerRate = Fuel->ConsumptionRatePerGenerator > 1e-8
            ? Generator->PowerProductionMW / Fuel->ConsumptionRatePerGenerator
            : Fuel->EnergyValueMJ * (Fluid ? 1000.0 : 1.0) / 60.0;
        const double Upper = FMath::Min(1000000.0, S->Target.RatePerMinute * EnergyPerRate);
        if (!FMath::IsFinite(Upper) || Upper < 0.1) continue;
        Request.GeneratorClassPath = Generator->ClassPath;
        auto Evaluate = [&](double Net)
        {
            Request.TargetNetPowerMW = Net;
            FSFPPlanResult Trial = SolvePower(Request);
            if (!Trial.bSuccess || Trial.bResourceSourceLimitsExceeded)
            {
                LastFailure = !Trial.ErrorMessage.IsEmpty() ? SFPLocalization::Translate(Trial.ErrorMessage)
                    : BText(TEXT("Die zusätzlichen Rohstoffe überschreiten die eingestellten Grenzen."),
                        TEXT("Additional resources exceed the configured limits."));
                return false;
            }
            FSFPPlanResult Combined; FString TrialError;
            if (!ApplyByproduct(Base, Trial, Combined, TrialError)) { LastFailure = TrialError; return false; }
            if (!Found || Trial.NetPowerMW > Extension.NetPowerMW)
            { Extension = MoveTemp(Trial); Found = true; }
            return true;
        };
        if (Evaluate(Upper)) continue;
        if (!Evaluate(0.1)) continue;
        double Low = 0.1, High = Upper;
        for (int32 I = 0; I < 16 && High-Low > FMath::Max(0.01, Upper*0.0001); ++I)
        {
            const double Mid = (Low+High)*0.5;
            if (Evaluate(Mid)) Low = Mid; else High = Mid;
        }
    }
    if (!Found)
    { Error = BText(TEXT("Aus diesem Überschuss konnte keine positive Nettoleistung innerhalb der Rohstofflimits geplant werden."),
        TEXT("No positive net power could be planned from this surplus within the resource limits."));
        if (!LastFailure.IsEmpty()) Error += TEXT(" ") + LastFailure;
        return false; }
    Extension.Warnings.AddUnique(TEXT("Strom aus Nebenprodukten: begrenzte Suche mit bis zu acht konstanten Generatorvarianten bei 100 Prozent Takt; kein globales Maximum."));
    return true;
}
