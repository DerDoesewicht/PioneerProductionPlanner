#include "Widgets/SSFPPlannerWindow.h"
#include "SFPPlannerStyle.h"
#include "Widgets/SSFPGraphPanel.h"
#include "SFPPlannerSolver.h"
#include "SFPBuildChecklist.h"
#include "FGPlayerController.h"
#include "SFPLocalization.h"
#include "SFPNumberFormatting.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SWidgetSwitcher.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SWrapBox.h"
#include "Framework/Application/SlateApplication.h"
#include "Layout/WidgetPath.h"
#include "Rendering/DrawElements.h"

namespace
{
// Proposals remain visibly provisional until explicitly added to the plan.
class SByproductProposalBorder : public SBorder
{
public:
    virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& Geometry, const FSlateRect& Cull,
        FSlateWindowElementList& Elements, int32 Layer, const FWidgetStyle& Style, bool Enabled) const override
    {
        const int32 Top = SBorder::OnPaint(Args, Geometry, Cull, Elements, Layer, Style, Enabled);
        const FVector2D Size = Geometry.GetLocalSize();
        const FVector2D Corners[] = { FVector2D(1,1), FVector2D(Size.X-1,1), Size-FVector2D(1,1), FVector2D(1,Size.Y-1), FVector2D(1,1) };
        for (int32 Side=0; Side<4; ++Side)
        {
            const FVector2D Delta = Corners[Side+1]-Corners[Side];
            const double Length = Delta.Size();
            if (Length <= 0) continue;
            for (double D=0; D<Length; D+=14)
            {
                TArray<FVector2D> Segment{ Corners[Side]+Delta*(D/Length), Corners[Side]+Delta*(FMath::Min(D+8,Length)/Length) };
                FSlateDrawElement::MakeLines(Elements, Top+1, Geometry.ToPaintGeometry(), Segment,
                    ESlateDrawEffect::None, FLinearColor(0.95f,0.7f,0.2f,1), true, 1.0f);
            }
        }
        return Top+1;
    }
};
FText BT(const TCHAR* De, const TCHAR* En) { return FText::FromString(SFPLocalization::Select(De, En)); }
FString RateLabel(const FString& Name, double Rate)
{ return SFPLocalization::Translate(Name) + TEXT(": ") + FSFPNumberFormatting::Decimal(Rate) + TEXT("/min"); }
}
TSharedRef<SWidget> SSFPPlannerWindow::BuildByproductsTab()
{
    return SNew(SVerticalBox)
        + SVerticalBox::Slot().AutoHeight().Padding(6)
        [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text(BT(TEXT("Nebenprodukte verwerten"), TEXT("Use by-products")))
            .Font(FCoreStyle::GetDefaultFontStyle(TEXT("Bold"), 15)) ]
        + SVerticalBox::Slot().AutoHeight().Padding(6)
        [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text(BT(
            TEXT("Vorschläge für freie Überschüsse. Prüfen ist optional. Produkt hinzufügen übernimmt die Produktion direkt; Strom hinzufügen plant bei passenden Brennstoffen die Kette bis zum Generator. Bestehende Produktion bleibt unverändert. Vorschläge sind Alternativen; nach jeder Übernahme wird neu geprüft. Eine neue Planberechnung ersetzt ergänzte Verwertungszweige; gespeicherte Pläne behalten sie."),
            TEXT("Suggestions for unused surplus. Preview is optional. Add product applies production directly; Add power plans the chain through to generators for compatible fuels. Existing production stays unchanged. Suggestions are alternatives; availability is checked again after each addition. Recalculating the plan replaces added processing branches; saved plans retain them."))) ]
        + SVerticalBox::Slot().AutoHeight().Padding(6)
        [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(BT(TEXT("Vorschläge aktualisieren"), TEXT("Refresh suggestions")))
            .OnClicked(this, &SSFPPlannerWindow::RefreshByproducts) ]
        + SVerticalBox::Slot().AutoHeight().Padding(6)
        [ SAssignNew(ByproductSearchBox, SEditableTextBox).Style(&SFPPlannerStyle::Input()).HintText(BT(TEXT("Produkt oder Rezept suchen, z. B. Treibstoff"), TEXT("Search product or recipe, e.g. Fuel")))
            .OnTextChanged_Lambda([this](const FText& Value)
            { ByproductFilter = Value.ToString(); ByproductPage = 0; RenderByproducts(); }) ]
        + SVerticalBox::Slot().FillHeight(1)
        [ SAssignNew(ByproductScroll, SScrollBox).ScrollBarStyle(&SFPPlannerStyle::ScrollBar()) + SScrollBox::Slot()[ SAssignNew(ByproductRows, SVerticalBox) ] ];
}

FReply SSFPPlannerWindow::RefreshByproducts()
{
    ByproductPreview.Reset(); ByproductPreviewRecipe.Empty(); ByproductMessage.Empty();
    ByproductSuggestions.Reset(); ByproductPage = 0; GraphByproductPage = 0;
    if (Solver.IsValid() && CurrentPlan.IsValid() && CurrentPlan->bSuccess)
    {
        FString Error;
        if (!Solver->RefreshIfRecipeAvailabilityChanged(PlayerController.IsValid() ? PlayerController->GetWorld() : nullptr, Error))
            ByproductMessage = SFPLocalization::Translate(Error);
        else ByproductSuggestions = Solver->SuggestByproducts(*CurrentPlan);
    }
    RenderByproducts();
    return FReply::Handled();
}

void SSFPPlannerWindow::RenderByproducts()
{
    RenderByproductsInto(ByproductRows, false);
    RenderByproductsInto(GraphByproductRows, true);
}

void SSFPPlannerWindow::RenderByproductsInto(const TSharedPtr<SVerticalBox>& Rows, bool bGraph)
{
    int32& Page = bGraph ? GraphByproductPage : ByproductPage;
    if (!Rows.IsValid()) return;
    Rows->ClearChildren();
    TSharedPtr<SVerticalBox> Destination = Rows;
    auto Text = [&Destination](const FString& Value, bool Bold = false)
    {
        Destination->AddSlot().AutoHeight().Padding(8,4)
        [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text(SFPLocalization::Text(Value)).AutoWrapText(true)
            .Font(FCoreStyle::GetDefaultFontStyle(Bold ? TEXT("Bold") : TEXT("Regular"), Bold ? 12 : 10)) ];
    };
    if (!ByproductMessage.IsEmpty()) Text(ByproductMessage);
    if (CurrentPlan.IsValid() && CurrentPlan->ByproductGrossPowerMW > 0)
    {
        Text(FString::Printf(TEXT("%s: %s MW · %d %s"),
            *SFPLocalization::Select(TEXT("Strom aus Nebenprodukten (brutto)"), TEXT("By-product power (gross)")),
            *FSFPNumberFormatting::Decimal(CurrentPlan->ByproductGrossPowerMW), CurrentPlan->ByproductGeneratorCount,
            *SFPLocalization::Select(TEXT("Generatoren"), TEXT("generators"))), true);
        const double Net = CurrentPlan->bPowerProductionPlan ? CurrentPlan->NetPowerMW
            : CurrentPlan->ByproductGrossPowerMW - CurrentPlan->TotalBasePowerMW;
        Text(FString::Printf(TEXT("%s: %s MW"),
            *SFPLocalization::Select(TEXT("Bilanz nach gesamtem Planverbrauch"), TEXT("Balance after total plan consumption")),
            *FSFPNumberFormatting::Decimal(Net)));
    }
    if (ByproductSuggestions.IsEmpty())
    {
        Text(SFPLocalization::Select(
            TEXT("Keine passenden freigeschalteten Verwertungsrezepte gefunden. Zuerst einen Plan mit freien Nebenprodukten berechnen. Direkte Rückführungs- und Katalysatorrezepte werden nicht vorgeschlagen."),
            TEXT("No suitable unlocked processing recipes found. Calculate a plan with unused by-products first. Direct recycling and catalyst-return recipes are not suggested.")));
        return;
    }
    if (ByproductPreview.IsValid())
    {
        Text(SFPLocalization::Select(TEXT("Vorschau – noch nicht im Plan"), TEXT("Preview – not part of the plan yet")), true);
        int32 Machines = 0;
        for (const auto& N : ByproductPreview->Nodes) Machines += N.BuiltMachineCount;
        Text(FString::Printf(TEXT("%d %s · %s MW"), Machines,
            *SFPLocalization::Select(TEXT("zusätzliche Maschinen"), TEXT("additional machines")),
            *FSFPNumberFormatting::Decimal(ByproductPreview->TotalBasePowerMW)));
        if (ByproductPreview->bPowerProductionPlan)
            Text(FString::Printf(TEXT("%s → %s: %s MW %s · %s MW %s"),
                *SFPLocalization::Translate(ByproductPreview->SelectedFuelDisplayName),
                *SFPLocalization::Translate(ByproductPreview->SelectedGeneratorDisplayName),
                *FSFPNumberFormatting::Decimal(ByproductPreview->GrossPowerMW), *SFPLocalization::Select(TEXT("brutto"), TEXT("gross")),
                *FSFPNumberFormatting::Decimal(ByproductPreview->NetPowerMW), *SFPLocalization::Select(TEXT("netto"), TEXT("net"))), true);
        for (const auto& T : ByproductPreview->Targets) Text(RateLabel(T.DisplayName, T.RatePerMinute), true);
        bool ExtraResources = false;
        for (const auto& N : ByproductPreview->Nodes)
        {
            if (N.Type != ESFPPlanNodeType::Source && N.Type != ESFPPlanNodeType::Cycle) continue;
            const bool Existing = ByproductPreview->SuppliedInputRates.Contains(N.ClassPath);
            if (!Existing) ExtraResources = true;
            Text(SFPLocalization::Select(Existing ? TEXT("Aus Überschuss: ") : TEXT("Zusätzlich: "),
                Existing ? TEXT("From surplus: ") : TEXT("Additional: ")) + RateLabel(N.Title, N.RatePerMinute));
        }
        if (!ExtraResources) Text(SFPLocalization::Select(TEXT("Keine zusätzlichen externen Rohstoffe."), TEXT("No additional external resources.")));
        for (const auto& N : ByproductPreview->Nodes)
            if (N.Type == ESFPPlanNodeType::Machine || N.Type == ESFPPlanNodeType::Generator)
                Text(FString::Printf(TEXT("%d × %s · %s MW"), N.BuiltMachineCount,
                    *SFPLocalization::Translate(N.Title), *FSFPNumberFormatting::Decimal(N.PowerMW)));
        for (const auto& N : ByproductPreview->Nodes)
            if (N.Type == ESFPPlanNodeType::Byproduct)
                Text(SFPLocalization::Select(TEXT("Neues Nebenprodukt: "), TEXT("New by-product: ")) + RateLabel(N.Title, N.RatePerMinute));
        for (const auto& W : ByproductPreview->Warnings) Text(SFPLocalization::Translate(W));
        if (CurrentPlan.IsValid() && CurrentPlan->bPowerProductionPlan && !ByproductPreview->bPowerProductionPlan)
            Text(SFPLocalization::Select(TEXT("Die zusätzliche Last reduziert die Nettoleistung; Generatoren werden nicht vergrößert."),
                TEXT("The additional load reduces net power; generators are not expanded.")));
        Rows->AddSlot().AutoHeight().Padding(8)
        [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(BT(TEXT("Zum Plan hinzufügen"), TEXT("Add to plan")))
            .ClickMethod(EButtonClickMethod::MouseDown)
            .IsEnabled_Lambda([this](){return !bByproductActionPending && !bSharedPlanRequestPending;})
            .OnClicked_Lambda([this]()
            { return ApplyByproductSelection(ByproductPreviewRecipe, bByproductPowerPreview); }) ];
    }
    TArray<FSFPByproductSuggestion> Visible;
    for (const auto& S : ByproductSuggestions)
    {
        if (bGraph && !S.Inputs.ContainsByPredicate([this](const FSFPPlannerItemRate& I)
            { return I.ClassPath == GraphByproductItem; })) continue;
        if (bGraph || ByproductFilter.IsEmpty() || SFPLocalization::Translate(S.RecipeName).Contains(ByproductFilter, ESearchCase::IgnoreCase)
            || SFPLocalization::Translate(S.Target.DisplayName).Contains(ByproductFilter, ESearchCase::IgnoreCase)
            || S.Inputs.ContainsByPredicate([&](const FSFPPlannerItemRate& I)
                { return SFPLocalization::Translate(I.DisplayName).Contains(ByproductFilter, ESearchCase::IgnoreCase); }))
            Visible.Add(S);
    }
    if (Visible.IsEmpty())
        Text(SFPLocalization::Select(TEXT("Für dieses Nebenprodukt ist kein passender Vorschlag verfügbar."),
            TEXT("No matching suggestion is available for this by-product.")));
    const int32 Pages = FMath::Max(1, FMath::DivideAndRoundUp(Visible.Num(), 10));
    Page = FMath::Clamp(Page, 0, Pages - 1);
    Text(FString::Printf(TEXT("%s %d / %d · %d %s"),
        *SFPLocalization::Select(TEXT("Seite"), TEXT("Page")), Page+1, Pages, Visible.Num(),
        *SFPLocalization::Select(TEXT("Vorschläge"), TEXT("suggestions"))), true);
    auto Nav = SNew(SHorizontalBox);
    for (int32 Direction : {-1, 1})
        Nav->AddSlot().AutoWidth().Padding(8)
        [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(Direction < 0 ? BT(TEXT("Zurück"), TEXT("Previous")) : BT(TEXT("Weiter"), TEXT("Next")))
            .IsEnabled(Direction < 0 ? Page > 0 : Page + 1 < Pages)
            .OnClicked_Lambda([this, Direction, bGraph]() { (bGraph ? GraphByproductPage : ByproductPage) += Direction; RenderByproducts(); return FReply::Handled(); }) ];
    Rows->AddSlot().AutoHeight()[Nav];
    for (int32 I = Page*10; I < FMath::Min(Visible.Num(), (Page+1)*10); ++I)
    {
        const auto S = Visible[I];
        Destination = SNew(SVerticalBox);
        Text(SFPLocalization::Select(TEXT("Vorschlag: "), TEXT("Suggestion: ")) + SFPLocalization::Translate(S.RecipeName), true);
        FString Ingredients = SFPLocalization::Select(TEXT("Direkte Zutaten: "), TEXT("Direct ingredients: "));
        for (int32 J = 0; J < S.Inputs.Num(); ++J)
        {
            if (J > 0) Ingredients += TEXT(" · ");
            Ingredients += RateLabel(S.Inputs[J].DisplayName, S.Inputs[J].RatePerMinute);
        }
        Text(Ingredients);
        Text(SFPLocalization::Select(TEXT("Möglicher Ertrag vor Maschinenkonfiguration: "), TEXT("Potential output before machine configuration: "))
            + RateLabel(S.Target.DisplayName, S.Target.RatePerMinute));
        Text(FString::Printf(TEXT("%d %s"), S.AdditionalInputKinds,
            *SFPLocalization::Select(TEXT("zusätzliche direkte Zutatenarten; genaue Lieferkette unter Prüfen."),
                TEXT("additional direct ingredient types; preview shows the complete supply chain."))));

        auto Actions = SNew(SWrapBox).UseAllottedSize(true);
        Actions->AddSlot().Padding(4)
        [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(BT(TEXT("Als Produkt prüfen"), TEXT("Preview product")))
            .ClickMethod(EButtonClickMethod::MouseDown)
            .IsEnabled_Lambda([this](){return !bByproductActionPending && !bSharedPlanRequestPending;})
            .OnClicked_Lambda([this, S]() { return PreviewByproductSelection(S, false); }) ];
        Actions->AddSlot().Padding(4)
        [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(BT(TEXT("Produkt hinzufügen"), TEXT("Add product")))
            .ClickMethod(EButtonClickMethod::MouseDown)
            .IsEnabled_Lambda([this](){return !bByproductActionPending && !bSharedPlanRequestPending;})
            .OnClicked_Lambda([this, S]() { return ApplyByproductSelection(S.RecipePath, false); }) ];
        if (Solver.IsValid() && Solver->CanPowerByproduct(S))
        {
            Actions->AddSlot().Padding(4)
            [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(BT(TEXT("Strom daraus prüfen"), TEXT("Preview power")))
            .ClickMethod(EButtonClickMethod::MouseDown)
            .IsEnabled_Lambda([this](){return !bByproductActionPending && !bSharedPlanRequestPending;})
                .OnClicked_Lambda([this, S]() { return PreviewByproductSelection(S, true); }) ];
            Actions->AddSlot().Padding(4)
            [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(BT(TEXT("Strom hinzufügen"), TEXT("Add power")))
            .ClickMethod(EButtonClickMethod::MouseDown)
            .IsEnabled_Lambda([this](){return !bByproductActionPending && !bSharedPlanRequestPending;})
                .OnClicked_Lambda([this, S]() { return ApplyByproductSelection(S.RecipePath, true); }) ];
        }
        Destination->AddSlot().AutoHeight().Padding(8,4)[Actions];
        Rows->AddSlot().AutoHeight().Padding(6)
        [ SNew(SByproductProposalBorder).Padding(6).BorderImage(SFPPlannerStyle::Card())
            .BorderBackgroundColor(FLinearColor(0.04f,0.045f,0.05f,1))[Destination.ToSharedRef()] ];
    }
}

FReply SSFPPlannerWindow::PreviewByproductSelection(const FSFPByproductSuggestion& Suggestion, bool bPower)
{
    if (!Solver.IsValid() || !CurrentPlan.IsValid()) return FReply::Handled();
    auto Preview = MakeShared<FSFPPlanResult>(); FString Error;
    const bool Success = bPower
        ? Solver->PreviewByproductPower(*CurrentPlan, Suggestion, *Preview, Error)
        : Solver->PreviewByproduct(*CurrentPlan, Suggestion, *Preview, Error);
    if (Success)
    {
        ByproductPreview = Preview; ByproductPreviewRecipe = Suggestion.RecipePath;
        bByproductPowerPreview = bPower; ByproductMessage.Empty();
    }
    else { ByproductPreview.Reset(); ByproductMessage = Error; }
    RenderByproducts();
    if (ByproductScroll.IsValid()) ByproductScroll->ScrollToStart();
    if (GraphByproductScroll.IsValid()) GraphByproductScroll->ScrollToStart();
    return FReply::Handled();
}

FReply SSFPPlannerWindow::ApplyByproductSelection(const FString& RecipePath, bool bPower)
{
    if(bByproductActionPending || bSharedPlanRequestPending) return FReply::Handled();
    const FString StableRecipePath=RecipePath;
    const TWeakPtr<FSFPPlanResult> QueuedPlan=CurrentPlan;
    bByproductActionPending=true;
    StatusText=SFPLocalization::Select(TEXT("Verwertung wird zum Graph hinzugefügt …"),TEXT("Adding processing to the graph …"));
    UE_LOG(LogTemp,Display,TEXT("[PPP 1.9.1 Add] queued power=%d recipe=%s"),bPower?1:0,*StableRecipePath);
    RegisterActiveTimer(0.01f,FWidgetActiveTimerDelegate::CreateLambda([this,StableRecipePath,bPower,QueuedPlan](double,float){
        bByproductActionPending=false;
        if(CurrentPlan!=QueuedPlan.Pin() || bSharedPlanRequestPending){
            StatusText=SFPLocalization::Select(TEXT("Plan wurde geändert; Hinzufügen bitte erneut ausführen."),TEXT("Plan changed; please add again."));
            return EActiveTimerReturnType::Stop;
        }
        CommitByproductSelection(StableRecipePath,bPower);
        return EActiveTimerReturnType::Stop;
    }));
    return FReply::Handled();
}

FReply SSFPPlannerWindow::CommitByproductSelection(const FString& RecipePath, bool bPower)
{
    if (!Solver.IsValid() || !CurrentPlan.IsValid())
    {
        ByproductMessage=SFPLocalization::Select(TEXT("Hinzufügen fehlgeschlagen: kein berechneter Plan verfügbar."),TEXT("Could not add: no calculated plan available."));
        StatusText=ByproductMessage;RenderByproducts();return FReply::Handled();
    }
    FSFPByproductSuggestion Request; Request.RecipePath = RecipePath;
    FSFPPlanResult Extension, Combined; FString Error;
    const bool Success = bPower
        ? Solver->PreviewByproductPower(*CurrentPlan, Request, Extension, Error)
        : Solver->PreviewByproduct(*CurrentPlan, Request, Extension, Error);
    if (!Success || !Solver->ApplyByproduct(*CurrentPlan, Extension, Combined, Error))
    {
        if(Error.IsEmpty()) Error=SFPLocalization::Select(TEXT("Keine gültige Erweiterung berechnet; Rezept, freie Überschüsse und Eingangslimits prüfen."),TEXT("No valid extension calculated; check recipe, remaining surplus and input limits."));
        ByproductPreview.Reset(); ByproductMessage=SFPLocalization::Select(TEXT("Hinzufügen fehlgeschlagen: "),TEXT("Could not add: "))+Error;
        StatusText=ByproductMessage;
        UE_LOG(LogTemp,Warning,TEXT("[PPP 1.9.1 Add] failed: %s"),*ByproductMessage);
        RenderByproducts();
        if (ByproductScroll.IsValid()) ByproductScroll->ScrollToStart();
        if (GraphByproductScroll.IsValid()) GraphByproductScroll->ScrollToStart();
        return FReply::Handled();
    }
    FSlateApplication::Get().ReleaseAllPointerCapture();
    FSlateApplication::Get().DismissAllMenus();
    GraphByproductMenu.Reset();
    CurrentPlan = MakeShared<FSFPPlanResult>(MoveTemp(Combined));
    FSFPBuildChecklist::Attach(PlayerController.Get(), CurrentPlan);
    if (GraphPanel.IsValid())
    {
        SetGraphPlan(CurrentPlan);
        ActiveTabIndex=4;
        if(TabSwitcher.IsValid()) TabSwitcher->SetActiveWidgetIndex(ActiveTabIndex);
        GraphPanel->FocusLatestProcessingGroup();
        const TWeakPtr<SSFPGraphPanel> WeakGraph=GraphPanel;
        RegisterActiveTimer(0.01f,FWidgetActiveTimerDelegate::CreateLambda([WeakGraph](double,float){
            const auto Graph=WeakGraph.Pin();
            if(Graph.IsValid()) Graph->FocusLatestProcessingGroup();
            return EActiveTimerReturnType::Stop;
        }));
    }
    LastFactoryPowerDemandMW = CurrentPlan->TotalBasePowerMW;
    bSharedPlanContentDirty = bSharedPlanMode && !ActiveSharedPlanFileName.IsEmpty();
    RefreshRecipeChoices(CurrentPlan);
    RefreshInputBudgets(CurrentPlan, true);
    PersistCurrentPlan(false);
    StatusText = SFPLocalization::Select(TEXT("Nebenprodukt-Verwertung zum Plan hinzugefügt."),
        TEXT("By-product processing added to the plan."));
    UE_LOG(LogTemp,Display,TEXT("[PPP 1.9.1 Add] applied nodes=%d edges=%d"),CurrentPlan->Nodes.Num(),CurrentPlan->Edges.Num());
    RefreshByproducts();
    if (ByproductScroll.IsValid()) ByproductScroll->ScrollToStart();
    if (GraphByproductScroll.IsValid()) GraphByproductScroll->ScrollToStart();
    return FReply::Handled();
}

void SSFPPlannerWindow::OpenGraphByproductSuggestions(int32 NodeId, FVector2D ScreenPosition)
{
    if (!CurrentPlan.IsValid() || !GraphPanel.IsValid()) return;
    const auto* Node = CurrentPlan->Nodes.FindByPredicate([NodeId](const FSFPPlanNode& N)
        { return N.Id == NodeId && N.Type == ESFPPlanNodeType::Byproduct; });
    if (!Node) return;
    GraphByproductItem = Node->ClassPath;
    const FString Name = SFPLocalization::Translate(Node->Title);
    const float Height = FMath::Clamp(static_cast<float>(GraphPanel->GetCachedGeometry().GetLocalSize().Y)-32, 240.0f, 720.0f);
    const float Width = FMath::Clamp(static_cast<float>(GraphPanel->GetCachedGeometry().GetLocalSize().X)-32, 320.0f, 780.0f);
    auto Content = SNew(SBox).WidthOverride(Width).MaxDesiredHeight(Height)
    [ SNew(SBorder).Padding(10).BorderImage(SFPPlannerStyle::Card())
      .BorderBackgroundColor(FLinearColor(0.025f,0.035f,0.045f,1))
      [ SNew(SVerticalBox)
        + SVerticalBox::Slot().AutoHeight().Padding(6)
        [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Font(FCoreStyle::GetDefaultFontStyle(TEXT("Bold"),14))
            .Text(FText::FromString(SFPLocalization::Select(TEXT("Nebenprodukt: "),TEXT("By-product: "))+Name)) ]
        + SVerticalBox::Slot().AutoHeight().Padding(6)
        [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text(BT(
            TEXT("Gestrichelt = Vorschlag, noch nicht im Plan. Prüfen zeigt die Maschinen und den Bedarf. Hinzufügen übernimmt die Kette rechts in einen eigenen Bereich. Eine neue Planberechnung ersetzt ergänzte Zweige."),
            TEXT("Dashed = suggestion, not part of the plan yet. Preview shows machines and inputs. Add places the chain in its own region on the right. Recalculating the plan replaces added branches."))) ]
        + SVerticalBox::Slot().AutoHeight().Padding(6)
        [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true)
          .Text_Lambda([this](){return SFPLocalization::Text(ByproductMessage);}) ]
        + SVerticalBox::Slot().AutoHeight().Padding(6)
        [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(BT(TEXT("Schließen"),TEXT("Close"))).OnClicked_Lambda([]()
            { FSlateApplication::Get().DismissAllMenus(); return FReply::Handled(); }) ]
        + SVerticalBox::Slot().FillHeight(1)
        [ SAssignNew(GraphByproductScroll,SScrollBox).ScrollBarStyle(&SFPPlannerStyle::ScrollBar())
            + SScrollBox::Slot()[ SAssignNew(GraphByproductRows,SVerticalBox) ] ]
      ] ];
    RefreshByproducts();
    GraphByproductMenu = FSlateApplication::Get().PushMenu(GraphPanel.ToSharedRef(), FWidgetPath(), Content,
        ScreenPosition, FPopupTransitionEffect(FPopupTransitionEffect::ContextMenu));
}
