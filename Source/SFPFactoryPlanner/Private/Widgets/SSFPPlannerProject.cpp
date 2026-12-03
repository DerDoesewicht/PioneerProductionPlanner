#include "Widgets/SSFPPlannerWindow.h"
#include "SFPPlannerStyle.h"
#include "Widgets/SSFPGraphPanel.h"
#include "SFPBuildChecklist.h"
#include "SFPPlannerHotkey.h"
#include "SFPLocalization.h"
#include "FGPlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Engine/LocalPlayer.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/Input/SSearchBox.h"
#include "Widgets/Layout/SWidgetSwitcher.h"

FString SSFPPlannerWindow::LocalViewUserKey() const
{
    if (PlayerController.IsValid())
    {
        if (const APlayerState* PS = PlayerController->GetPlayerState<APlayerState>())
            if (PS->GetUniqueId().IsValid()) return PS->GetUniqueId().ToString();
        if (const ULocalPlayer* Local = PlayerController->GetLocalPlayer())
            return FString::Printf(TEXT("local-%d"),Local->GetControllerId());
    }
    return TEXT("local-0");
}

void SSFPPlannerWindow::SetGraphPlan(const TSharedPtr<FSFPPlanResult>& Plan)
{
    bConfirmNewProject = false;
    if (!GraphPanel.IsValid()) return;
    GraphPanel->SaveLocalView(ActiveTabIndex);
    if (Plan.IsValid() && Plan->ViewStateId.IsEmpty())
        Plan->ViewStateId = FGuid::NewGuid().ToString(EGuidFormats::Digits);
    GraphPanel->SetPlan(Plan);
}

void SSFPPlannerWindow::RestoreViewTab()
{
    if (!GraphPanel.IsValid()) return;
    HandleSelectTab(GraphPanel->SavedTabIndex(ActiveTabIndex));
}

FReply SSFPPlannerWindow::HandleNewProject()
{
    if (bSharedPlanRequestPending) return FReply::Handled();
    if (!bConfirmNewProject)
    {
        bConfirmNewProject = true;
        StatusText = SFPLocalization::Select(
            TEXT("Alles zurücksetzen? Aktuelle Eingaben, Graph, Nebenprodukt-Zweige, Baufortschritt und Autosave werden geleert. Benannte und Multiplayer-Pläne bleiben erhalten. Mit ALLES ZURÜCKSETZEN bestätigen oder Abbrechen wählen."),
            TEXT("Reset everything? Current inputs, graph, processing branches, build progress and autosave will be cleared. Named and multiplayer plans remain saved. Choose RESET EVERYTHING to confirm or Cancel."));
        return FReply::Handled();
    }
    FString Path, Error;
    if (!FSFPPlannerPersistence::DeleteLastPlan(Path,Error))
    {
        bConfirmNewProject = false;
        StatusText = SFPLocalization::Select(TEXT("Zurücksetzen fehlgeschlagen: "),TEXT("Reset failed: ")) + Error;
        return FReply::Handled();
    }
    // No shared-delete RPC and no named-plan deletion: this only discards local working state.
    FSFPBuildChecklist::ClearActiveProject(PlayerController.Get());
    FSlateApplication::Get().DismissAllMenus();
    if (GraphPanel.IsValid()) GraphPanel->ForgetLocalView();
    CurrentPlan.Reset(); SelectedTargets.Reset(); SelectedProduct.Reset(); SelectedSupplies.Reset();
    InputBudgets.Reset(); RecipeChoiceRows.Reset(); RecipeOverrides.Reset(); MachineSettingsOverrides.Reset(); ResourceSourceMixes.Reset();
    ByproductPreview.Reset(); ByproductSuggestions.Reset(); ByproductPreviewRecipe.Empty(); ByproductFilter.Empty();
    ByproductMessage.Empty(); GraphByproductItem.Empty(); ByproductPage = GraphByproductPage = 0;
    bByproductPowerPreview = false;
    SearchText.Empty(); PlanNameText.Empty(); PowerCalculationError.Empty();
    SelectedSavedPlan.Reset(); PendingSharedPlanSelection.Empty(); ActiveSharedPlanFileName.Empty();
    IgnoreNextSharedChangeFileName.Empty(); ActiveSharedPlanRevision = 0;
    bSharedPlanMode = false; bSharedPlanRequestPending = false; bAutomaticSharedProgressSave = false;
    bSharedProgressDirty = false; bSharedPlanContentDirty = false; bCarryCurrentPlanProgress = false;
    bPowerFromInputs = false; bPowerAllowAdditionalInputs = false; bPowerInputsDirty = false;
    PowerSupplies.Reset(); SelectedPowerSupply.Reset(); RefreshPowerSupplyRows();
    bInputPlanning = false; bShowProductSearch = true; bOnlyAvailable = true; MachineGuidanceState = 0;
    TargetRate = 60; PowerTargetNetMW = 1000; LastFactoryPowerDemandMW = 0;
    LastMaximumPowerCalculationSeconds = SmoothedMaximumPowerCalculationSeconds = 0;
    bUseCurrentFactoryPowerDemand = false; PowerReservePercent = 10; PowerGeneratorClockPercent = 100;
    PassiveAlienPowerAugmenters = FueledAlienPowerAugmenters = 0; EstimatedConnectionLengthMeters = 10;
    bCapturingPlannerHotkey = false; SFPPlannerHotkey::SetCaptureInProgress(false);
    SelectedPipeline.Reset(); SelectedConveyor.Reset(); SelectedConveyorLift.Reset();
    SelectedPowerGenerator.Reset(); SelectedPowerFuel.Reset();
    if (ProductSearchBox.IsValid()) ProductSearchBox->SetText(FText::GetEmpty());
    if (ByproductSearchBox.IsValid()) ByproductSearchBox->SetText(FText::GetEmpty());
    if (PlanNameInput.IsValid()) PlanNameInput->SetText(FText::GetEmpty());
    if (ProductList.IsValid()) ProductList->ClearSelection();
    if (TargetList.IsValid()) TargetList->RequestListRefresh();
    if (InputBudgetList.IsValid()) InputBudgetList->RequestListRefresh();
    if (RecipeChoiceList.IsValid()) RecipeChoiceList->RequestListRefresh();
    if (SavedPlanCombo.IsValid()) SavedPlanCombo->ClearSelection();
    RefreshProducts(); RefreshTransportChoices(); RefreshPowerChoices(); RefreshSupplyRows();
    RefreshRecipeChoices(nullptr); RefreshNamedPlans(); RenderByproducts();
    ActiveTabIndex = 0;
    if (GraphPanel.IsValid())
    {
        GraphPanel->SetPlan(nullptr);
        GraphPanel->ForgetLocalView(); // Also discard any stale empty-project view.
        GraphPanel->SetPlan(nullptr);
    }
    HandleSelectTab(0);
    bConfirmNewProject = false;
    StatusText = SFPLocalization::Select(TEXT("Neues Projekt bereit. Gespeicherte Pläne bleiben erhalten."),
        TEXT("New project ready. Saved plans have been retained."));
    return FReply::Handled();
}

void SSFPPlannerWindow::SavePresentationState()
{
    if (GraphPanel.IsValid()) GraphPanel->SaveLocalView(ActiveTabIndex);
}
