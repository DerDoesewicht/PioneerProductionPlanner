#include "SFPPlannerSolver.h"

FSFPPlanResult FSFPPlannerSolver::PreferCoProductRecipes(const FSFPPlanResult& Base) const
{
    // Discover actual primary production, not the unrelated primary output of
    // a recipe selected only to obtain a secondary item (e.g. cobalt for steam).
    TMap<FString, double> PrimaryRates;
    TMap<FString, double> SecondaryRates;
    auto RecipeFor = [this](const FSFPPlanNode& Node)
    {
        return Recipes.FindByPredicate([&](const FSFPPlannerRecipe& R) { return R.ClassPath == Node.RecipeClassPath; });
    };
    TSet<int32> PrimaryChain;
    TArray<int32> Pending;
    for (const FSFPPlanNode& Node : Base.Nodes)
        if (Node.Type == ESFPPlanNodeType::Target) { PrimaryChain.Add(Node.Id); Pending.Add(Node.Id); }
    for (int32 I = 0; I < Pending.Num(); ++I)
    for (const FSFPPlanEdge& Edge : Base.Edges)
    {
        if (Edge.TargetNodeId != Pending[I] || Edge.RatePerMinute <= 1e-8
            || !Base.Nodes.IsValidIndex(Edge.SourceNodeId) || PrimaryChain.Contains(Edge.SourceNodeId)) continue;
        const FSFPPlanNode& Source = Base.Nodes[Edge.SourceNodeId];
        const FSFPPlannerRecipe* Recipe = RecipeFor(Source);
        if (Source.Type == ESFPPlanNodeType::Machine && (!Recipe || Recipe->Products.IsEmpty()
            || Recipe->Products[0].ClassPath != Edge.ItemClassPath)) continue;
        PrimaryChain.Add(Source.Id);
        Pending.Add(Source.Id);
    }
    for (const FSFPPlanNode& Node : Base.Nodes)
    {
        if (Node.Type != ESFPPlanNodeType::Machine || Node.MachineCount <= 1e-8) continue;
        const FSFPPlannerRecipe* Recipe = RecipeFor(Node);
        if (!Recipe || Recipe->Products.IsEmpty()) continue;
        if (PrimaryChain.Contains(Node.Id) && Node.ProducedItemClassPath == Recipe->Products[0].ClassPath)
            PrimaryRates.FindOrAdd(Node.ProducedItemClassPath) += Node.MachineCount * Recipe->Products[0].RatePerMinute * Node.ProductionBoost;
        else if (Node.ProducedItemClassPath != Recipe->Products[0].ClassPath
            && !Base.RecipeOverrides.Contains(Node.ProducedItemClassPath))
            SecondaryRates.FindOrAdd(Node.ProducedItemClassPath) += Node.RatePerMinute;
    }
    if (SecondaryRates.IsEmpty()) return Base;

    // Existing coproducts have already been pooled by BalanceMaterials. Search
    // alternatives only where a separate secondary-output branch still runs.
    struct FCandidate { FString Item, Recipe; double Coverage = 0; };
    TArray<FCandidate> Candidates;
    for (const FSFPPlannerRecipe& Recipe : Recipes)
    {
        if (Recipe.Products.Num() < 2 || Recipe.bDirectResourceExtraction
            || (Base.bOnlyAvailableRecipes && !Recipe.bAvailable)) continue;
        const FSFPPlannerItemRate& Primary = Recipe.Products[0];
        const double* ExistingRate = PrimaryRates.Find(Primary.ClassPath);
        if (!ExistingRate || Primary.RatePerMinute <= 1e-8
            || Base.RecipeOverrides.Contains(Primary.ClassPath)) continue;
        // No unpacking/catalyst shortcut: the primary item must be real output.
        if (Recipe.Ingredients.ContainsByPredicate([&](const FSFPPlannerItemRate& I) { return I.ClassPath == Primary.ClassPath; })) continue;
        double Coverage = 0;
        for (int32 I = 1; I < Recipe.Products.Num(); ++I)
        {
            const FSFPPlannerItemRate& Product = Recipe.Products[I];
            if (const double* Needed = SecondaryRates.Find(Product.ClassPath))
                Coverage += FMath::Min(1.0, *ExistingRate * Product.RatePerMinute / Primary.RatePerMinute / FMath::Max(1e-8, *Needed));
        }
        if (Coverage > 1e-8) Candidates.Add({Primary.ClassPath, Recipe.ClassPath, Coverage});
    }
    Candidates.Sort([](const FCandidate& A, const FCandidate& B)
    {
        if (A.Coverage != B.Coverage) return A.Coverage > B.Coverage;
        return A.Recipe < B.Recipe;
    });
    auto FallbackScore = [&](const FSFPPlanResult& Plan)
    {
        double Score = 0;
        for (const FSFPPlanNode& Node : Plan.Nodes)
        {
            const double* InitialRate = SecondaryRates.Find(Node.ProducedItemClassPath);
            if (!InitialRate || Node.Type != ESFPPlanNodeType::Machine) continue;
            const FSFPPlannerRecipe* Recipe = RecipeFor(Node);
            if (!Recipe || Recipe->Products.IsEmpty()) continue;
            // A branch requested for the secondary item is additional supply.
            // Primary-production nodes contribute their coproduct for free.
            Score += Node.RatePerMinute / FMath::Max(1e-8, *InitialRate);
        }
        return Score;
    };
    auto ExternalRates = [](const FSFPPlanResult& Plan)
    {
        TMap<FString, double> Rates;
        for (const FSFPPlanNode& Node : Plan.Nodes)
        {
            if (Node.Type != ESFPPlanNodeType::Source && Node.Type != ESFPPlanNodeType::Cycle) continue;
            const bool bRaw = Plan.Edges.ContainsByPredicate([&](const FSFPPlanEdge& E)
            { return E.SourceNodeId == Node.Id && E.TransportKind == TEXT("resource_node"); });
            if (!bRaw) Rates.FindOrAdd(Node.ClassPath) += Node.RatePerMinute;
        }
        return Rates;
    };
    const TMap<FString, double> OriginalExternal = ExternalRates(Base);
    FSFPPlanResult Best = Base;
    double BestScore = FallbackScore(Base);
    TMap<FString, FString> AutomaticRecipes;
    TMap<FString, double> AutomaticLimits;
    // Bounded deterministic local search, not a promise of a global optimum.
    // Each trial starts from the targets and is fully balanced; failed trials
    // cannot mutate the accepted plan or silently turn into external imports.
    const int32 TrialCount = FMath::Min(12, Candidates.Num());
    for (int32 I = 0; I < TrialCount && BestScore > 1e-8; ++I)
    {
        const FCandidate& Candidate = Candidates[I];
        TMap<FString, FString> Choices = AutomaticRecipes;
        TMap<FString, double> Limits = AutomaticLimits;
        if (const FString* Old = Choices.Find(Candidate.Item)) Limits.Remove(*Old);
        Choices.Add(Candidate.Item, Candidate.Recipe);
        Limits.Add(Candidate.Recipe, PrimaryRates[Candidate.Item]);
        FSFPPlanResult Trial = SolveInternal(Base.Targets, Base.bOnlyAvailableRecipes, Base.RecipeOverrides,
            Base.EstimatedConnectionLengthMeters, Base.SelectedConveyorClassPath, Base.SelectedConveyorLiftClassPath,
            Base.SuppliedInputRates, Base.bEnforceSupplyLimits, Base.MachineSettings, Base.ResourceSourceMixes,
            Base.SelectedPipelineClassPath, Choices, Limits, false);
        if (!Trial.bSuccess) continue;
        bool bExtraImport = false;
        for (const auto& Input : ExternalRates(Trial))
        {
            const double Allowed = OriginalExternal.FindRef(Input.Key);
            if (Input.Value > Allowed + 1e-6 * FMath::Max(1.0, Allowed)) { bExtraImport = true; break; }
        }
        if (bExtraImport) continue;
        const double Score = FallbackScore(Trial);
        if (Score + 1e-6 < BestScore)
        {
            Best = MoveTemp(Trial);
            BestScore = Score;
            AutomaticRecipes = MoveTemp(Choices);
            AutomaticLimits = MoveTemp(Limits);
        }
    }
    return Best;
}
