#include "SFPBuildChecklist.h"
#include "SFPPlannerStyle.h"
#include "SFPBuildProgressMath.h"
#include "SFPChecklistNavigation.h"
#include "SFPPlannerPersistence.h"
#include "SFPPlannerRemoteCallObject.h"
#include "SFPPlannerUI.h"
#include "SFPLocalization.h"
#include "SFPNumberFormatting.h"
#include "FGPlayerController.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/Pawn.h"
#include "Containers/Ticker.h"
#include "HAL/PlatformTime.h"
#include "Styling/CoreStyle.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Input/SNumericEntryBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Widgets/Text/STextBlock.h"

namespace
{
FText L(const TCHAR* De, const TCHAR* En) { return SFPLocalization::Text(SFPLocalization::Select(De, En)); }
struct FChecklistState
{
    TSharedPtr<FSFPPlanResult> Plan;
    TSharedPtr<SWidget> HUD;
    TWeakObjectPtr<UGameViewportClient> Viewport;
    TWeakObjectPtr<UWorld> World;
    bool bAutomatic = false;
    bool bCapturingBaseline = false;
    bool bDirty = false;
    double NextScan = 0;
    double LastSave = 0;
    double PendingSince = 0;
    int32 PendingRequest = 0;
    int32 Revision = 0;
    TArray<int32> PendingNodeIds;
    FString Status;
    int32 Page = 0;
    int32 HUDPage = 0;
    TMap<int32, int32> GraphRanks;
};
TMap<TWeakObjectPtr<AFGPlayerController>, FChecklistState> States;
FTSTicker::FDelegateHandle TickHandle;
int32 RequestSerial = 0;
FChecklistState* StateFor(AFGPlayerController* Player) { return States.Find(TWeakObjectPtr<AFGPlayerController>(Player)); }

int32 OpenGroups(const FChecklistState& State)
{
    int32 Count = 0;
    if (State.Plan.IsValid())
    {
        for (const auto& Node : State.Plan->Nodes)
        {
            if (FSFPBuildChecklist::Required(Node) > 0 && !Node.bCompleted) ++Count;
        }
    }
    return Count;
}

bool MakeQuery(const FSFPPlanNode& Node, FSFPBuildQuery& Query)
{
    Query.Required = FSFPBuildChecklist::Required(Node);
    Query.bIncludeExisting = Node.bIncludeExistingBuilds;
    if (Query.Required <= 0 || Query.Required > 1000000 || !Node.ClassPath.StartsWith(TEXT("/"))) return false;
    Query.ClassPath = Node.ClassPath;
    if (Node.Type == ESFPPlanNodeType::Generator) return true; // Physical construction, not fuel supply verification.
    if (Node.RecipeClassPath.StartsWith(TEXT("/")))
    { Query.RecipeClassPath = Node.RecipeClassPath; return true; }
    if (Node.RecipeClassPath.StartsWith(TEXT("SFP.StandardMiner|"))
        || Node.RecipeClassPath.StartsWith(TEXT("SFP.DirectFluidExtractor|")))
    {
        TArray<FString> Parts;
        Node.RecipeClassPath.ParseIntoArray(Parts, TEXT("|"));
        if (Parts.Num() < 3) return false;
        if (Parts.Num() == 4) // Mineral/oil deposit: descriptor + purity must match.
        { Query.ResourceClassPath = Parts[2]; Query.Purity = FCString::Atoi(*Parts[3]); }
        // Water extractors have no deposit; their exact buildable class is sufficient.
        return true;
    }
    // S+ modular miner heads/modules have no equivalent mCurrentRecipe. Never guess completion.
    return false;
}
void MarkChanged(AFGPlayerController* Player, FChecklistState& State)
{
    State.bDirty = true;
    ++State.Revision;
    FSFPPlannerUI::RefreshBuildProgress(Player);
}
void Save(FChecklistState& State)
{
    if (!State.bDirty || !State.Plan.IsValid()) return;
    FString Path, Error;
    if (FSFPPlannerPersistence::SaveLastPlan(*State.Plan, Path, Error)) State.bDirty = false;
    else State.Status = SFPLocalization::Select(TEXT("Fortschritt nicht gespeichert: "), TEXT("Progress not saved: ")) + Error;
    State.LastSave = FPlatformTime::Seconds();
}
void InvalidateScan(FChecklistState& State)
{
    State.PendingRequest = 0; State.PendingNodeIds.Reset();
    State.NextScan = FPlatformTime::Seconds() + 5.0;
}

class SBuildChecklistPanel : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SBuildChecklistPanel) {} SLATE_ARGUMENT(AFGPlayerController*, Player) SLATE_ARGUMENT(bool, Interactive) SLATE_END_ARGS()
    void Construct(const FArguments& Args)
    {
        Player = Args._Player; bInteractive = Args._Interactive;
        ChildSlot [ SAssignNew(Root, SVerticalBox) ];
        Refresh();
    }
    void Tick(const FGeometry& Geometry, double Now, float Delta) override
    {
        SCompoundWidget::Tick(Geometry, Now, Delta);
        auto* State = StateFor(Player.Get());
        const int32 Revision = State ? State->Revision : -1;
        if (Revision != LastRevision || DisplayCulture != SFPLocalization::Language()) Refresh();
    }
private:
    TWeakObjectPtr<AFGPlayerController> Player;
    TSharedPtr<SVerticalBox> Root;
    bool bInteractive = false;
    FString DisplayCulture;
    int32 LastRevision = -2;
    void Text(const FText& Value, const FLinearColor& Color = FLinearColor::White, int32 Size = 11)
    {
        Root->AddSlot().AutoHeight().Padding(3, 3)
        [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text(Value).AutoWrapText(true).ColorAndOpacity(Color)
            .Font(FCoreStyle::GetDefaultFontStyle(TEXT("Regular"), Size)) ];
    }
    void Refresh()
    {
        Root->ClearChildren(); DisplayCulture = SFPLocalization::Language();
        auto* State = StateFor(Player.Get()); LastRevision = State ? State->Revision : -1;
        if (!State || !State->Plan.IsValid())
        { Text(L(TEXT("Zuerst einen Plan berechnen."), TEXT("Calculate a plan first."))); return; }
        const auto Plan = State->Plan;
        const TWeakObjectPtr<AFGPlayerController> Key = Player;
        Text(L(TEXT("PLANNER · BAULISTE"), TEXT("PLANNER · BUILD LIST")), FLinearColor(1.f, .62f, .13f), 14);
        if (bInteractive)
        {
            Root->AddSlot().AutoHeight().Padding(3)
            [ SNew(SCheckBox).Style(&SFPPlannerStyle::Check()).IsChecked(Plan->bBuildListVisible ? ECheckBoxState::Checked : ECheckBoxState::Unchecked)
                .OnCheckStateChanged_Lambda([Key](ECheckBoxState Check)
                { if (auto* S = StateFor(Key.Get())) { S->Plan->bBuildListVisible = Check == ECheckBoxState::Checked; MarkChanged(Key.Get(), *S); } })
                [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text(L(TEXT("Bauliste im Spiel anzeigen"), TEXT("Show build list in game"))) ] ];
            Root->AddSlot().AutoHeight().Padding(3)
            [ SNew(SCheckBox).Style(&SFPPlannerStyle::Check()).IsEnabled(Plan->bBuildProjectStarted && !State->bCapturingBaseline).IsChecked(State->bAutomatic ? ECheckBoxState::Checked : ECheckBoxState::Unchecked)
                .OnCheckStateChanged_Lambda([Key](ECheckBoxState Check)
                { if (auto* S = StateFor(Key.Get())) { S->bAutomatic = Check == ECheckBoxState::Checked; InvalidateScan(*S); S->Status.Empty(); ++S->Revision; } })
                [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text(L(TEXT("Automatische Erkennung im Baubereich"), TEXT("Automatic detection in build area"))) ] ];
            auto Settings = SNew(SHorizontalBox);
            Settings->AddSlot().AutoWidth().Padding(3)
            [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).IsEnabled(!Plan->bBuildProjectStarted && !State->bCapturingBaseline).Text(L(TEXT("Bauprojekt starten"), TEXT("Start build project")))
                .OnClicked_Lambda([Key]()
                {
                    if (auto* S = StateFor(Key.Get()); S && Key.IsValid() && Key->GetPawn())
                    {
                        S->Plan->BuildAreaCenter = Key->GetPawn()->GetActorLocation(); S->Plan->bHasBuildArea = true;
                        S->Plan->BuildProjectId = FGuid::NewGuid().ToString(EGuidFormats::Digits);
                        S->Plan->bBuildProjectStarted = false;
                        S->bCapturingBaseline = true; S->bAutomatic = true; InvalidateScan(*S);
                        S->NextScan = 0;
                        S->Status = SFPLocalization::Select(TEXT("Bestand wird erfasst – bitte erst nach der Bestätigung bauen."), TEXT("Capturing existing factories – wait for confirmation before building."));
                        MarkChanged(Key.Get(), *S);
                    }
                    return FReply::Handled();
                }) ];
            Settings->AddSlot().AutoWidth().Padding(3)
            [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).IsEnabled(Plan->bBuildProjectStarted || State->bCapturingBaseline)
                .Text(L(TEXT("Projekt stoppen"), TEXT("Stop project")))
                .OnClicked_Lambda([Key]()
                {
                    if (auto* S = StateFor(Key.Get()))
                    {
                        S->bAutomatic = false; S->bCapturingBaseline = false;
                        S->Plan->bBuildProjectStarted = false; S->Plan->BuildProjectId.Empty();
                        InvalidateScan(*S); S->Status.Empty(); MarkChanged(Key.Get(), *S);
                    }
                    return FReply::Handled();
                }) ];
            Settings->AddSlot().AutoWidth().Padding(3)
            [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text(L(TEXT("Radius (m)"), TEXT("Radius (m)"))) ];
            Settings->AddSlot().AutoWidth().Padding(3)
            [ SNew(SBox).WidthOverride(90)
                [ SNew(SNumericEntryBox<double>).EditableTextBoxStyle(&SFPPlannerStyle::Input()).IsEnabled(!Plan->bBuildProjectStarted && !State->bCapturingBaseline).MinValue(50).MaxValue(5000).Value(Plan->BuildAreaRadiusMeters)
                    .OnValueCommitted_Lambda([Key](double Value, ETextCommit::Type)
                    { if (auto* S = StateFor(Key.Get()); S && FMath::IsFinite(Value)) { S->Plan->BuildAreaRadiusMeters = FMath::Clamp(Value, 50., 5000.); InvalidateScan(*S); MarkChanged(Key.Get(), *S); } }) ] ];
            Settings->AddSlot().AutoWidth().Padding(3)
            [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text(L(TEXT("Hintergrund (%)"), TEXT("Background (%)"))) ];
            Settings->AddSlot().AutoWidth().Padding(3)
            [ SNew(SBox).WidthOverride(80)
                [ SNew(SNumericEntryBox<double>).EditableTextBoxStyle(&SFPPlannerStyle::Input()).MinValue(0).MaxValue(85).Value(Plan->BuildListOpacity * 100.)
                    .OnValueCommitted_Lambda([Key](double Value, ETextCommit::Type)
                    { if (auto* S = StateFor(Key.Get()); S && FMath::IsFinite(Value)) { S->Plan->BuildListOpacity = FMath::Clamp(Value / 100., 0., .85); MarkChanged(Key.Get(), *S); } }) ] ];
            Root->AddSlot().AutoHeight()[Settings];
            Text(L(TEXT("Plan überall laden; vor Ort Bauprojekt starten und die Bestandsaufnahme abwarten. Automatisch zählen nur danach neu gebaute passende Maschinen. Altbestand lässt sich pro Gruppe bewusst einschließen. Ein neues Projekt setzt die Maschinenzähler zurück. Takt/Sloops bleiben Bauvorgaben."),
                TEXT("Load a plan anywhere; start the project at the building site and wait for the baseline capture. Only newly built matching machines count automatically. Existing factories can be explicitly included per group. Starting a new project resets the machine counters. Clock/sloops remain build instructions.")), FLinearColor(.7f,.75f,.8f));
        }
        if (!Plan->bBuildProjectStarted && !State->bCapturingBaseline)
            Text(L(TEXT("Bereit zum Planen · vor Ort Bauprojekt starten"), TEXT("Ready for planning · start the project at the building site")), FLinearColor(1,.65f,.2f));
        Text(SFPLocalization::Text(FString::Printf(TEXT("%s · Radius %.0f m"),
            State->bAutomatic ? TEXT("AUTO") : *SFPLocalization::Select(TEXT("PAUSIERT / MANUELL"), TEXT("PAUSED / MANUAL")), Plan->BuildAreaRadiusMeters)), FLinearColor(.7f,.8f,.85f));
        if (!State->Status.IsEmpty()) Text(SFPLocalization::Text(State->Status), FLinearColor(1,.65f,.2f));
        TArray<int32> Indices;
        int32 Complete = 0, Total = 0;
        for (int32 I = 0; I < Plan->Nodes.Num(); ++I)
        {
            const auto& Node = Plan->Nodes[I]; if (FSFPBuildChecklist::Required(Node) <= 0) continue;
            ++Total;
            if (Node.bCompleted) ++Complete;
            if (bInteractive || !Node.bCompleted) Indices.Add(I);
        }
        Text(SFPLocalization::Text((SFPLocalization::IsGerman() ? FString::Printf(TEXT("%d / %d Gruppen fertig"), Complete, Total) : FString::Printf(TEXT("%d / %d groups complete"), Complete, Total))));
        Indices.Sort([&](int32 A, int32 B)
        {
            const auto& Left = Plan->Nodes[A];
            const auto& Right = Plan->Nodes[B];
            const int32* LeftRank = State->GraphRanks.Find(Left.Id);
            const int32* RightRank = State->GraphRanks.Find(Right.Id);
            if (LeftRank && RightRank) return *LeftRank < *RightRank;
            if (LeftRank || RightRank) return LeftRank != nullptr;
            // Only used before the graph publishes its actual layout.
            if (Left.Depth != Right.Depth) return Left.Depth > Right.Depth;
            return Left.Id < Right.Id;
        });
        State->HUDPage = SFPChecklistNavigation::Step(State->HUDPage, 0, OpenGroups(*State));
        const int32 PageSize = bInteractive ? 10 : 4;
        const int32 Pages = FMath::Max(1, FMath::DivideAndRoundUp(Indices.Num(), PageSize));
        State->Page = FMath::Clamp(State->Page, 0, Pages - 1);
        const int32 Page = bInteractive ? State->Page : State->HUDPage;
        if (bInteractive)
        {
            auto HUDNav = SNew(SHorizontalBox);
            for (int32 Direction : {-1, 1})
            {
                HUDNav->AddSlot().AutoWidth().Padding(3)
                [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(Direction < 0 ? L(TEXT("◀ HUD zurück"), TEXT("◀ HUD previous")) : L(TEXT("HUD weiter ▶"), TEXT("HUD next ▶")))
                    .OnClicked_Lambda([Key, Direction]()
                    {
                        FSFPBuildChecklist::StepHUDPage(Key.Get(), Direction, false);
                        return FReply::Handled();
                    }) ];
            }
            HUDNav->AddSlot().AutoWidth().Padding(8,3)
                [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text_Lambda([Key]() { return FSFPBuildChecklist::HUDPageText(Key.Get()); }) ];
            Root->AddSlot().AutoHeight()[HUDNav];
            auto Nav = SNew(SHorizontalBox);
            for (int32 Direction : {-1, 1})
                Nav->AddSlot().AutoWidth().Padding(3)
                [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(SFPLocalization::Text(Direction < 0 ? TEXT("◀") : TEXT("▶")))
                    .OnClicked_Lambda([Key, Direction]() { if (auto* S = StateFor(Key.Get())) { S->Page += Direction; ++S->Revision; } return FReply::Handled(); }) ];
            Root->AddSlot().AutoHeight()[Nav];
        }
        if (Pages > 1) Text(SFPLocalization::Text((SFPLocalization::IsGerman() ? FString::Printf(TEXT("Seite %d / %d"), Page + 1, Pages) : FString::Printf(TEXT("Page %d / %d"), Page + 1, Pages))));
        for (int32 Row = Page * PageSize; Row < FMath::Min((Page + 1) * PageSize, Indices.Num()); ++Row)
        {
            const auto& Node = Plan->Nodes[Indices[Row]];
            const int32 Id = Node.Id;
            FSFPBuildQuery Query; const bool Supported = MakeQuery(Node, Query);
            auto Box = SNew(SVerticalBox);
            FString Title = SFPLocalization::Translate(Node.Title);
            Box->AddSlot().AutoHeight()[ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text(SFPLocalization::Text(FString::Printf(TEXT("%s%d / %d  %s"),
                Node.bCompleted ? TEXT("✓ ") : TEXT(""), FSFPBuildChecklist::Done(Node), FSFPBuildChecklist::Required(Node), *Title)))
                .Font(FCoreStyle::GetDefaultFontStyle(TEXT("Bold"), 12)).ColorAndOpacity(Node.bCompleted ? FLinearColor(.3f,.85f,.5f) : FLinearColor::White) ];
            FString Detail = SFPLocalization::Translate(Node.Detail);
            if (!bInteractive && Detail.Len() > 150) Detail = Detail.Left(147) + TEXT("…");
            Box->AddSlot().AutoHeight()[ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text(SFPLocalization::Text(Detail)).Font(FCoreStyle::GetDefaultFontStyle(TEXT("Regular"), 10)) ];
            const FString Clock = FSFPNumberFormatting::Decimal(Node.ConfiguredClockPercent, 1);
            FString Config = (SFPLocalization::IsGerman() ? FString::Printf(TEXT("Takt max. %s%% · Sloops/Maschine %d"), *Clock, Node.SomersloopCount) : FString::Printf(TEXT("Clock max. %s%% · Sloops/machine %d"), *Clock, Node.SomersloopCount));
            if (Node.bOverrideProductionBoost)
                Config = SFPLocalization::IsGerman() ? FString::Printf(TEXT("Takt max. %s%%"), *Clock) : FString::Printf(TEXT("Clock max. %s%%"), *Clock);
            if (Node.BalancedClockPercent > 0.0)
                Config = FString::Printf(TEXT("%d × %s%%"), Node.BuiltMachineCount, *FSFPNumberFormatting::Decimal(Node.BalancedClockPercent, 3));
            if (Node.bOverrideProductionBoost)
                Config += FString::Printf(TEXT(" · Boost x%s (manual)"), *FSFPNumberFormatting::Decimal(Node.ProductionBoost, 3));
            if (Node.PartialClockPercent > 0) Config += (SFPLocalization::IsGerman() ? FString::Printf(TEXT(" · letzte %s%%"), *FSFPNumberFormatting::Decimal(Node.PartialClockPercent, 1)) : FString::Printf(TEXT(" · last %s%%"), *FSFPNumberFormatting::Decimal(Node.PartialClockPercent, 1)));
            if (!Supported) Config += SFPLocalization::Select(TEXT(" · manuell"), TEXT(" · manual"));
            Box->AddSlot().AutoHeight()[ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text(SFPLocalization::Text(Config)).Font(FCoreStyle::GetDefaultFontStyle(TEXT("Regular"), 10)) ];
            if (bInteractive)
            {
                Box->AddSlot().AutoHeight().Padding(3)
                [ SNew(SCheckBox).Style(&SFPPlannerStyle::Check()).IsEnabled(Supported && Plan->bBuildProjectStarted && !State->bCapturingBaseline)
                    .IsChecked(Node.bIncludeExistingBuilds ? ECheckBoxState::Checked : ECheckBoxState::Unchecked)
                    .OnCheckStateChanged_Lambda([Key, Id](ECheckBoxState Check)
                    {
                        if (auto* S = StateFor(Key.Get()))
                        {
                            if (auto* N = S->Plan->Nodes.FindByPredicate([Id](const FSFPPlanNode& V){ return V.Id == Id; }))
                            {
                                N->bIncludeExistingBuilds = Check == ECheckBoxState::Checked;
                                InvalidateScan(*S); MarkChanged(Key.Get(), *S);
                            }
                        }
                    })
                    [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text(L(TEXT("Passenden Altbestand dieser Gruppe mitzählen"), TEXT("Include matching existing factories for this group"))) ] ];
                auto Buttons = SNew(SHorizontalBox);
                for (int32 Action : {-1, 1, 0, 2})
                {
                    const FText Label = Action == 0 ? SFPLocalization::Text(TEXT("AUTO")) : Action == 2 ? L(TEXT("Fertig / offen"), TEXT("Done / open")) : SFPLocalization::Text(Action < 0 ? TEXT("−1") : TEXT("+1"));
                    Buttons->AddSlot().AutoWidth().Padding(3)
                    [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).IsEnabled(!State->bCapturingBaseline).Text(Label).OnClicked_Lambda([Key, Id, Action]()
                        {
                            if (auto* S = StateFor(Key.Get()))
                                if (auto* N = S->Plan->Nodes.FindByPredicate([Id](const FSFPPlanNode& V){ return V.Id == Id; }))
                                {
                                    const int32 Need = FSFPBuildChecklist::Required(*N);
                                    const int32 Done = FSFPBuildChecklist::Done(*N);
                                    FSFPBuildChecklist::SetDone(*N, Action == 0 ? N->ObservedBuildCount : Action == 2 ? (N->bCompleted ? 0 : Need) : Done + Action);
                                    MarkChanged(Key.Get(), *S);
                                }
                            return FReply::Handled();
                        }) ];
                }
                Box->AddSlot().AutoHeight()[Buttons];
            }
            Root->AddSlot().AutoHeight().Padding(0,4)
                [ SNew(SBorder).BorderImage(SFPPlannerStyle::Card())
                    .BorderBackgroundColor(FLinearColor(.04f,.055f,.065f,bInteractive ? .85f : 0.f)).Padding(6)[Box] ];
        }
        if (Indices.IsEmpty()) Text(L(TEXT("Keine offenen Maschinen."), TEXT("No open machines.")), FLinearColor(.3f,.85f,.5f));
        if (!bInteractive) Text(L(TEXT("Alt + Bild ↑ / Bild ↓: Seite wechseln\nPlanner → Bauliste: ausblenden / korrigieren"), TEXT("Alt + Page Up / Page Down: change page\nPlanner → Build list: hide / adjust")), FLinearColor(.7f,.75f,.8f), 9);
    }
};

bool Tick(float)
{
    const double Now = FPlatformTime::Seconds();
    for (auto It = States.CreateIterator(); It; ++It)
    {
        auto& State = It.Value(); auto* Player = It.Key().Get();
        if (!IsValid(Player) || !State.World.IsValid() || Player->GetWorld() != State.World.Get())
        {
            Save(State);
            if (State.Viewport.IsValid() && State.HUD.IsValid()) State.Viewport->RemoveViewportWidgetContent(State.HUD.ToSharedRef());
            It.RemoveCurrent(); continue;
        }
        if (State.bDirty && Now - State.LastSave >= 2.) Save(State);
        if (!State.Plan.IsValid() || !State.bAutomatic || !State.Plan->bHasBuildArea
            || (!State.Plan->bBuildProjectStarted && !State.bCapturingBaseline)) continue;
        if (State.PendingRequest && Now - State.PendingSince < 60.) continue;
        if (Now < State.NextScan) continue;
        State.PendingRequest = ++RequestSerial; State.PendingSince = Now;
        State.NextScan = Now + 5.; State.PendingNodeIds.Reset();
        TArray<FSFPBuildQuery> Queries;
        for (const auto& Node : State.Plan->Nodes)
        {
            FSFPBuildQuery Query;
            if (MakeQuery(Node, Query))
            {
                if (State.bCapturingBaseline) Query.bIncludeExisting = false;
                Queries.Add(Query); State.PendingNodeIds.Add(Node.Id);
            }
        }
        if (Queries.IsEmpty() && !State.bCapturingBaseline) { State.PendingRequest = 0; continue; }
        if (Queries.Num() > 512)
        {
            State.PendingRequest = 0; State.bAutomatic = false; State.bCapturingBaseline = false;
            State.Status = SFPLocalization::Select(TEXT("Mehr als 512 Gruppen: manueller Fortschritt aktiv."), TEXT("More than 512 groups: manual progress enabled."));
            ++State.Revision; continue;
        }
        FString Error;
        if (!USFPPlannerRemoteCallObject::RequestBuildCounts(Player, State.PendingRequest, State.Plan->BuildProjectId, State.bCapturingBaseline, State.Plan->BuildAreaCenter,
            static_cast<float>(State.Plan->BuildAreaRadiusMeters), Queries, Error))
        { State.PendingRequest = 0; State.Status = Error; State.bAutomatic = false; State.bCapturingBaseline = false; ++State.Revision; }
    }
    return true;
}
}

int32 FSFPBuildChecklist::Required(const FSFPPlanNode& Node)
{
    return (Node.Type == ESFPPlanNodeType::Machine || Node.Type == ESFPPlanNodeType::Generator)
        ? FMath::Max(0, Node.BuiltMachineCount) : 0;
}
int32 FSFPBuildChecklist::Done(const FSFPPlanNode& Node)
{
    if (!Node.bBuildProgressInitialized) return Node.bCompleted ? Required(Node) : 0;
    return SFPBuildProgressMath::Done(Required(Node), Node.ObservedBuildCount, Node.ManualBuildCorrection);
}
void FSFPBuildChecklist::SetDone(FSFPPlanNode& Node, int32 Desired)
{
    const int32 Need = Required(Node);
    Node.ManualBuildCorrection = SFPBuildProgressMath::CorrectionFor(Need, Node.ObservedBuildCount, Desired);
    Node.bBuildProgressInitialized = true;
    Node.bCompleted = Need > 0 && Done(Node) >= Need;
}
void FSFPBuildChecklist::Startup()
{
    if (!TickHandle.IsValid()) TickHandle = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateStatic(&Tick), .5f);
}
void FSFPBuildChecklist::Shutdown()
{
    if (TickHandle.IsValid()) FTSTicker::GetCoreTicker().RemoveTicker(TickHandle);
    TickHandle.Reset();
    for (auto& Pair : States)
    {
        Save(Pair.Value);
        if (Pair.Value.Viewport.IsValid() && Pair.Value.HUD.IsValid())
            Pair.Value.Viewport->RemoveViewportWidgetContent(Pair.Value.HUD.ToSharedRef());
    }
    States.Reset();
}
void FSFPBuildChecklist::Attach(AFGPlayerController* Player, const TSharedPtr<FSFPPlanResult>& Plan)
{
    if (!IsValid(Player) || !Player->IsLocalController() || !Plan.IsValid() || !Plan->bSuccess) return;
    Startup();
    auto& State = States.FindOrAdd(TWeakObjectPtr<AFGPlayerController>(Player));
    if (State.Plan == Plan) return;
    Save(State);

    State.Plan = Plan; State.World = Player->GetWorld(); State.Page = 0; State.HUDPage = 0; State.GraphRanks.Reset();
    InvalidateScan(State); State.Status.Empty();
    // Showing a list never starts a baseline. Only the explicit Start button does.
    State.bCapturingBaseline = false;
    State.bAutomatic = Plan->bBuildProjectStarted && !Plan->BuildProjectId.IsEmpty();

    ++State.Revision;
    if (!State.HUD.IsValid() && GEngine && GEngine->GameViewport)
    {
        const TWeakObjectPtr<AFGPlayerController> Key(Player);
        State.Viewport = GEngine->GameViewport;
        State.HUD = SNew(SBox).HAlign(HAlign_Left).VAlign(VAlign_Fill).Padding(FMargin(24,24,0,180))
            .Visibility_Lambda([Key]()
            {
                auto* S = StateFor(Key.Get());
                return Key.IsValid() && S && S->Plan.IsValid() && S->Plan->bBuildListVisible
                    && !FSFPPlannerUI::IsOpen(Key.Get()) && !Key->bShowMouseCursor && Key->GetPawn()
                    && !Key->IsMoveInputIgnored() ? EVisibility::HitTestInvisible : EVisibility::Collapsed;
            })
            // Reserve the lower HUD area and fit the entire list, including its footer.
            // A desired-height cap alone lets the auto-height rows overflow.
            [ SNew(SScaleBox).Stretch(EStretch::ScaleToFit).StretchDirection(EStretchDirection::DownOnly)
                .HAlign(HAlign_Left).VAlign(VAlign_Top)
                [ SNew(SBox).WidthOverride(340)
                [ SNew(SBorder).BorderImage(SFPPlannerStyle::Card())
                    .BorderBackgroundColor_Lambda([Key]()
                    { auto* S = StateFor(Key.Get()); return FLinearColor(.015f,.025f,.035f,S && S->Plan.IsValid() ? S->Plan->BuildListOpacity : .25); })
                    .Padding(10)[ SNew(SBuildChecklistPanel).Player(Player).Interactive(false) ] ] ] ];
        State.Viewport->AddViewportWidgetContent(State.HUD.ToSharedRef(), 5);
    }
}
TSharedPtr<FSFPPlanResult> FSFPBuildChecklist::ActivePlan(AFGPlayerController* Player)
{
    auto* S = StateFor(Player); return S ? S->Plan : nullptr;
}
TSharedRef<SWidget> FSFPBuildChecklist::Controls(AFGPlayerController* Player)
{
    return SNew(SScrollBox).ScrollBarStyle(&SFPPlannerStyle::ScrollBar()) + SScrollBox::Slot()[ SNew(SBuildChecklistPanel).Player(Player).Interactive(true) ];
}
void FSFPBuildChecklist::Changed(AFGPlayerController* Player)
{
    if (auto* S = StateFor(Player)) MarkChanged(Player, *S);
}
void FSFPBuildChecklist::Receive(AFGPlayerController* Player, int32 RequestId, const TArray<int32>& Counts, const FString& Error)
{
    auto* S = StateFor(Player);
    if (!S || RequestId != S->PendingRequest || !S->Plan.IsValid()) return; // Discard stale replies after plan/area changes.
    S->PendingRequest = 0; S->NextScan = FPlatformTime::Seconds() + 5.;
    if (!Error.IsEmpty() || Counts.Num() != S->PendingNodeIds.Num())
    {
        S->Status = Error.IsEmpty() ? TEXT("Incomplete build scan; previous progress retained.") : Error;
        S->bCapturingBaseline = false; S->bAutomatic = false;
        ++S->Revision; return;
    }
    const bool StartedNow = S->bCapturingBaseline;
    bool ChangedAny = StartedNow;
    if (StartedNow)
    {
        S->bCapturingBaseline = false; S->Plan->bBuildProjectStarted = true;
        for (auto& Node : S->Plan->Nodes)
        {
            if (Required(Node) <= 0) continue;
            Node.ObservedBuildCount = 0; Node.ManualBuildCorrection = 0;
            Node.bBuildProgressInitialized = true; Node.bIncludeExistingBuilds = false; Node.bCompleted = false;
        }
    }
    for (int32 Index = 0; Index < Counts.Num(); ++Index)
    {
        auto* N = S->Plan->Nodes.FindByPredicate([&](const FSFPPlanNode& V){ return V.Id == S->PendingNodeIds[Index]; });
        if (!N || Counts[Index] < 0 || Counts[Index] > Required(*N)) continue;
        if (N->ObservedBuildCount == Counts[Index] && N->bBuildProgressInitialized) continue;
        // Normalize legacy completion before applying changes. Clamp at the physical group size,
        // so a manually completed group can become open again after a later demolition.
        if (!N->bBuildProgressInitialized) SetDone(*N, Done(*N));
        const int32 Desired = SFPBuildProgressMath::AfterObservation(Required(*N), N->ObservedBuildCount,
            N->ManualBuildCorrection, Counts[Index]);
        N->ObservedBuildCount = Counts[Index];
        SetDone(*N, Desired); ChangedAny = true;
    }
    if (StartedNow)
    {
        S->Status = SFPLocalization::Select(TEXT("Bauprojekt aktiv – ab jetzt werden neue Maschinen gezählt."), TEXT("Build project active – new machines now count."));
        ++S->Revision;
    }
    else if (!S->Status.IsEmpty()) { S->Status.Empty(); ++S->Revision; }
    if (ChangedAny) MarkChanged(Player, *S);
}


void FSFPBuildChecklist::PublishGraphOrder(const FSFPPlanResult* Plan, const TMap<int32, FVector2D>& Positions)
{
    if (!Plan) return;
    TArray<int32> Ordered;
    Positions.GetKeys(Ordered);
    Ordered.Sort([&Positions](int32 A, int32 B)
    {
        const FVector2D& Left = Positions.FindChecked(A);
        const FVector2D& Right = Positions.FindChecked(B);
        return SFPChecklistNavigation::Before(Left.X, Left.Y, A, Right.X, Right.Y, B);
    });
    for (auto& Pair : States)
    {
        auto& State = Pair.Value;
        if (State.Plan.Get() != Plan) continue;
        State.GraphRanks.Reset();
        for (int32 I = 0; I < Ordered.Num(); ++I) State.GraphRanks.Add(Ordered[I], I);
        ++State.Revision; // Updating order does not advance or reset the selected HUD page.
    }
}
bool FSFPBuildChecklist::StepHUDPage(AFGPlayerController* Player, int32 Direction, bool bRequireGameInput)
{
    auto* State = StateFor(Player);
    if (!IsValid(Player) || !Player->IsLocalController() || !State || !State->Plan.IsValid()) return false;
    if (bRequireGameInput && (!State->Plan->bBuildListVisible || FSFPPlannerUI::IsOpen(Player)
        || Player->bShowMouseCursor || Player->IsMoveInputIgnored() || !Player->GetPawn())) return false;
    const int32 Next = SFPChecklistNavigation::Step(State->HUDPage, Direction, OpenGroups(*State));
    if (Next != State->HUDPage) { State->HUDPage = Next; ++State->Revision; }
    return true;
}
FText FSFPBuildChecklist::HUDPageText(AFGPlayerController* Player)
{
    auto* State = StateFor(Player);
    if (!State) return FText::GetEmpty();
    const int32 Groups = OpenGroups(*State);
    const int32 Page = SFPChecklistNavigation::Step(State->HUDPage, 0, Groups);
    const int32 Pages = SFPChecklistNavigation::Pages(Groups);
    return SFPLocalization::Text(SFPLocalization::IsGerman()
        ? FString::Printf(TEXT("HUD-Seite %d / %d"), Page + 1, Pages)
        : FString::Printf(TEXT("HUD page %d / %d"), Page + 1, Pages));
}

void FSFPBuildChecklist::ClearActiveProject(AFGPlayerController* Player)
{
    if (auto* S = StateFor(Player))
    {
        InvalidateScan(*S); // Late server replies must not revive the previous project.
        S->Plan.Reset(); S->bDirty = false; S->bAutomatic = false; S->bCapturingBaseline = false;
        S->Page = S->HUDPage = 0; S->GraphRanks.Reset(); S->Status.Empty(); ++S->Revision;
    }
}
