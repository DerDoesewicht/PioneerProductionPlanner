#include "Widgets/SSFPPlannerWindow.h"
#include "SFPPlannerStyle.h"
#include "Widgets/SSFPGraphPanel.h"
#include "SFPPlannerSolver.h"
#include "SFPGraphRecipePreview.h"
#include "SFPLocalization.h"
#include "SFPNumberFormatting.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"
#include "Framework/Application/SlateApplication.h"
#include "Layout/WidgetPath.h"

namespace
{
FText RT(const TCHAR* DE, const TCHAR* EN) { return SFPLocalization::Text(SFPLocalization::Select(DE, EN)); }
FString RateText(const FSFPPlannerItemRate& Item, double Scale)
{
    return SFPLocalization::Translate(Item.DisplayName) + TEXT(": ")
        + FSFPNumberFormatting::Decimal(Item.RatePerMinute * Scale, 3)
        + (Item.Form == TEXT("liquid") || Item.Form == TEXT("gas") ? TEXT(" m³/min") : TEXT(" /min"));
}
}

void SSFPPlannerWindow::OpenGraphRecipes(int32 NodeId, FVector2D ScreenPosition)
{
    if (!CurrentPlan.IsValid() || !Solver.IsValid() || !GraphPanel.IsValid()) return;
    const auto* Node = CurrentPlan->Nodes.FindByPredicate([NodeId](const FSFPPlanNode& N)
        { return N.Id == NodeId && N.Type == ESFPPlanNodeType::Machine; });
    if (!Node || Node->ProducedItemClassPath.IsEmpty()) return;
    GraphRecipeBase = CurrentPlan;
    GraphRecipeNodeId = NodeId; GraphRecipeItem = Node->ProducedItemClassPath;
    GraphRecipeSelected = Node->RecipeClassPath;
    TArray<TSharedPtr<FSFPRecipeOption>> Options;
    Solver->GetRecipeOptionsForItemPath(GraphRecipeItem, bOnlyAvailable, Options);
    Options.StableSort([&](const TSharedPtr<FSFPRecipeOption>& A, const TSharedPtr<FSFPRecipeOption>& B)
        { return A->RecipeClassPath == GraphRecipeSelected && B->RecipeClassPath != GraphRecipeSelected; });
    TSharedPtr<SVerticalBox> Choices;
    auto Content = SNew(SBox)
        .WidthOverride(FMath::Clamp(static_cast<float>(GraphPanel->GetCachedGeometry().GetLocalSize().X)-24.0f, 560.0f, 1000.0f))
        .HeightOverride(FMath::Clamp(static_cast<float>(GraphPanel->GetCachedGeometry().GetLocalSize().Y)-24.0f, 300.0f, 720.0f))
        [ SNew(SBorder).Padding(18).BorderImage(SFPPlannerStyle::Card()).BorderBackgroundColor(SFPPlannerStyle::Header)
          [ SNew(SVerticalBox)
            + SVerticalBox::Slot().AutoHeight().Padding(4,0,4,14)
            [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Font(FCoreStyle::GetDefaultFontStyle(TEXT("Bold"),17))
              .Text(RT(TEXT("Rezept auswählen"),TEXT("Choose recipe"))) ]
            + SVerticalBox::Slot().FillHeight(1)
            [ SNew(SHorizontalBox)
              + SHorizontalBox::Slot().FillWidth(0.42f).Padding(0,0,12,0)
              [ SNew(SBorder).BorderImage(SFPPlannerStyle::Card()).BorderBackgroundColor(SFPPlannerStyle::Panel).Padding(8)
                [ SNew(SScrollBox).ScrollBarStyle(&SFPPlannerStyle::ScrollBar())
                  + SScrollBox::Slot()[ SAssignNew(Choices,SVerticalBox) ] ] ]
              + SHorizontalBox::Slot().FillWidth(0.58f)
              [ SNew(SBorder).BorderImage(SFPPlannerStyle::Card()).BorderBackgroundColor(SFPPlannerStyle::Background).Padding(12)
                [ SNew(SScrollBox).ScrollBarStyle(&SFPPlannerStyle::ScrollBar())
                  + SScrollBox::Slot()[ SAssignNew(GraphRecipePreviewRows,SVerticalBox) ] ] ]
            ]
            + SVerticalBox::Slot().AutoHeight().Padding(0,14,0,0)
            [ SNew(SHorizontalBox)
              + SHorizontalBox::Slot().FillWidth(1).Padding(0,0,10,0)
              [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::PrimaryButton()).Text(RT(TEXT("Übernehmen & neu berechnen"), TEXT("Apply & recalculate")))
                .IsEnabled_Lambda([this]() { return GraphRecipeBase.Pin() == CurrentPlan && CurrentPlan.IsValid()
                    && !GraphRecipeSelected.IsEmpty() && CurrentPlan->Nodes.ContainsByPredicate([this](const FSFPPlanNode& N)
                    { return N.Id == GraphRecipeNodeId && N.ByproductGroup == 0; }); })
                .OnClicked(this, &SSFPPlannerWindow::ApplyGraphRecipe) ]
              + SHorizontalBox::Slot().AutoWidth()
              [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(RT(TEXT("Abbrechen"), TEXT("Cancel"))).OnClicked_Lambda([]()
                { FSlateApplication::Get().DismissAllMenus(); return FReply::Handled(); }) ]
            ]
          ] ];
    for (const auto& Option : Options)
    {
        if (!Option.IsValid()) continue;
        const FString Path = Option->RecipeClassPath;
        const FString Label = (Path == Node->RecipeClassPath ? SFPLocalization::Select(TEXT("Aktuell: "), TEXT("Current: ")) : FString())
            + SFPLocalization::Translate(Option->DisplayName) + TEXT(" — ") + SFPLocalization::Translate(Option->MachineName);
        Choices->AddSlot().AutoHeight().Padding(3)
        [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).ContentPadding(10)
          .OnClicked_Lambda([this, Path]() { GraphRecipeSelected = Path; RenderGraphRecipePreview(); return FReply::Handled(); })
          [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text(SFPLocalization::Text(Label))
            .ColorAndOpacity_Lambda([this,Path]() { return GraphRecipeSelected == Path ? SFPPlannerStyle::Cyan : SFPPlannerStyle::Text; }) ] ];
    }
    RenderGraphRecipePreview();
    FSlateApplication::Get().PushMenu(GraphPanel.ToSharedRef(), FWidgetPath(), Content,
        ScreenPosition, FPopupTransitionEffect(FPopupTransitionEffect::ContextMenu));
}

void SSFPPlannerWindow::RenderGraphRecipePreview()
{
    if (!GraphRecipePreviewRows.IsValid()) return;
    GraphRecipePreviewRows->ClearChildren();
    auto Add = [this](const FString& Text)
    { GraphRecipePreviewRows->AddSlot().AutoHeight().Padding(4,7)
        [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text(SFPLocalization::Text(Text)) ]; };
    const auto Base = GraphRecipeBase.Pin();
    if (!Base.IsValid() || Base != CurrentPlan || !Solver.IsValid()) return;
    const auto* Node = Base->Nodes.FindByPredicate([this](const FSFPPlanNode& N) { return N.Id == GraphRecipeNodeId; });
    const auto* Recipe = Solver->GetRuntimeRecipes().FindByPredicate([this](const FSFPPlannerRecipe& R)
        { return R.ClassPath == GraphRecipeSelected; });
    if (!Node || !Recipe) return;
    const FSFPMachinePlanSettings Settings = MachineSettingsOverrides.FindRef(Recipe->ClassPath);
    const bool Automatic = MachineSettingsOverrides.FindRef(FSFPMachinePlanSettings::DefaultsKey()).bAutoOverclock;
    const auto Preview = SFPGraphRecipePreview::Calculate(*Recipe, GraphRecipeItem, Node->RatePerMinute, Settings, Automatic);
    Add(SFPLocalization::Translate(Recipe->DisplayName));
    if (!Preview.Valid) { Add(SFPLocalization::Select(TEXT("Keine gültige Mengenvorschau verfügbar."), TEXT("No valid rate preview available."))); return; }
    Add(SFPLocalization::Select(TEXT("Vorschau für den aktuellen Bedarf. Nach der Neuberechnung können gemeinsame Produktion und Nebenprodukte die Mengen verändern."),
        TEXT("Preview for current demand. Shared production and by-products may change these amounts after recalculation.")));
    const FString ClockText = Preview.Machines.BalancedClock > 0.0
        ? FString::Printf(TEXT("%d × %s%%"), Preview.Machines.BuiltMachines,
            *FSFPNumberFormatting::Decimal(Preview.Machines.BalancedClock * 100, 3))
        : FString::Printf(TEXT("%d × %s%% + %s%%"), Preview.Machines.FullClockMachines,
            *FSFPNumberFormatting::Decimal(Preview.Clock * 100, 2),
            *FSFPNumberFormatting::Decimal(Preview.Machines.PartialClock * 100, 2));
    Add(FString::Printf(TEXT("%s: %d → %d | %s"),
        *SFPLocalization::Select(TEXT("Maschinen"), TEXT("Machines")),
        Node->BuiltMachineCount, Preview.Machines.BuiltMachines, *ClockText));
    if (SFPProductionBoost::UsesOverride(Settings))
        Add(FString::Printf(TEXT("Boost x%s (manual)"), *FSFPNumberFormatting::Decimal(Preview.Boost, 3)));
    Add(SFPLocalization::Select(TEXT("Eingänge pro Minute:"), TEXT("Inputs per minute:")));
    if (Recipe->Ingredients.IsEmpty()) Add(TEXT("—"));
    for (const auto& I : Recipe->Ingredients) Add(RateText(I, Preview.Cycles));
    Add(SFPLocalization::Select(TEXT("Ausgänge pro Minute (einschließlich Nebenprodukte):"), TEXT("Outputs per minute (including by-products):")));
    for (const auto& O : Recipe->Products) Add(RateText(O, Preview.Cycles * Preview.Boost));
    if (Recipe->bDirectResourceExtraction || Recipe->bFuelPowered)
        Add(SFPLocalization::Select(TEXT("Förderquelle, Betriebsflüssigkeit und Brennstoff werden bei der vollständigen Neuberechnung berücksichtigt."),
            TEXT("Resource deposits, operating fluids and fuel are included in the full recalculation.")));
    if (Node->ByproductGroup > 0)
        Add(SFPLocalization::Select(TEXT("Dies ist ein ergänzter Nebenprodukt-Zweig. Hier ist die Rezeptansicht verfügbar; ändern Sie den Zweig über die Nebenprodukt-Auswahl."),
            TEXT("This is an added by-product branch. Recipe inspection is available here; change the branch through the by-product selection.")));
    else if (Base->Nodes.ContainsByPredicate([](const FSFPPlanNode& N) { return N.ByproductGroup > 0; }))
        Add(SFPLocalization::Select(TEXT("Achtung: Die Neuberechnung ersetzt ergänzte Nebenprodukt-Zweige. Anschließend können Sie diese erneut hinzufügen."),
            TEXT("Recalculation replaces added by-product branches. You can add them again afterwards.")));
    Add(SFPLocalization::Select(TEXT("Die Auswahl gilt als manuelle Rezeptvorgabe für dieses Produkt im gesamten Plan."),
        TEXT("This selection becomes a manual recipe override for this product throughout the plan.")));
}

FReply SSFPPlannerWindow::ApplyGraphRecipe()
{
    const auto Base = GraphRecipeBase.Pin();
    if (!Base.IsValid() || CurrentPlan != Base || !Solver.IsValid()) return FReply::Handled();
    const auto* Node = Base->Nodes.FindByPredicate([this](const FSFPPlanNode& N) { return N.Id == GraphRecipeNodeId; });
    if (!Node || Node->ByproductGroup > 0) return FReply::Handled();
    TArray<TSharedPtr<FSFPRecipeOption>> Options;
    Solver->GetRecipeOptionsForItemPath(GraphRecipeItem, bOnlyAvailable, Options);
    if (!Options.ContainsByPredicate([this](const TSharedPtr<FSFPRecipeOption>& O)
        { return O.IsValid() && O->RecipeClassPath == GraphRecipeSelected; })) return FReply::Handled();
    const auto PreviousOverrides = RecipeOverrides;
    RecipeOverrides.Add(GraphRecipeItem, GraphRecipeSelected);
    GraphPanel->PreserveRecipeView(GraphRecipeNodeId);
    if (Base->bPowerProductionPlan)
    {
        if (Base->bMaximumPowerPlan) HandleCalculateMaximumPower();
        else HandleCalculatePower();
    }
    else HandleCalculate();
    GraphPanel->CancelRecipeView();
    if (CurrentPlan == Base)
    {
        RecipeOverrides = PreviousOverrides;
        if (GraphRecipePreviewRows.IsValid()) GraphRecipePreviewRows->AddSlot().AutoHeight().Padding(4,7)
            [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text(SFPLocalization::Text(StatusText)) ];
    }
    else
    {
        HandleSelectTab(ActiveTabIndex);
        SavePresentationState();
        FSlateApplication::Get().DismissAllMenus();
    }
    return FReply::Handled();
}
