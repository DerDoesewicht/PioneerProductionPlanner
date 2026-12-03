#include "SSFPPlannerWindow.h"
#include "SFPPlannerSolver.h"
#include "SFPPlannerStyle.h"
#include "SFPPowerInputCapacity.h"
#include "SFPLocalization.h"
#include "SFPNumberFormatting.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Input/SNumericEntryBox.h"
#include "Widgets/Input/SSearchBox.h"
#include "Widgets/Text/STextBlock.h"

namespace
{
FText PowerInputText(const TCHAR* German,const TCHAR* English)
{ return FText::FromString(SFPLocalization::Select(German,English)); }
FString PowerInputUnit(const FString& Form)
{ return Form==TEXT("liquid") || Form==TEXT("gas") ? TEXT("m³/min") : TEXT("/min"); }
}

TSharedRef<SWidget> SSFPPlannerWindow::BuildPowerSupplyControls()
{
    FilterPowerSupplies(FText::GetEmpty());
    return SNew(SVerticalBox)
    + SVerticalBox::Slot().AutoHeight().Padding(0,4)
    [ SNew(SCheckBox).Style(&SFPPlannerStyle::Check())
      .IsChecked_Lambda([this](){return bPowerFromInputs?ECheckBoxState::Checked:ECheckBoxState::Unchecked;})
      .OnCheckStateChanged_Lambda([this](ECheckBoxState State){bPowerFromInputs=State==ECheckBoxState::Checked;bPowerInputsDirty=true;bCarryCurrentPlanProgress=false;bUseCurrentFactoryPowerDemand=false;})
      [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true)
        .Text(PowerInputText(TEXT("Maximum aus meinen vorhandenen Eingängen"),TEXT("Maximum from my available inputs"))) ] ]
    + SVerticalBox::Slot().AutoHeight()
    [ SNew(SVerticalBox).Visibility_Lambda([this](){return bPowerFromInputs?EVisibility::Visible:EVisibility::Collapsed;})
      + SVerticalBox::Slot().AutoHeight().Padding(0,4)
      [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true)
        .Text(PowerInputText(TEXT("Material suchen, hinzufügen und Leitungen × Menge pro Minute eingeben. Doppelte Materialien werden addiert. Rohstoffe oder fertiger Brennstoff sind möglich. Die Mengen gelten bereits am Fabrikeingang; vorgelagerter Abbau wird nicht mitgerechnet."),TEXT("Search and add materials, then enter lines × rate per minute. Duplicate materials are summed. Use raw materials or finished fuel. Inputs are already delivered; upstream extraction is not included."))) ]
      + SVerticalBox::Slot().AutoHeight().Padding(0,3)
      [ SNew(SSearchBox).Style(&SFPPlannerStyle::Search())
        .HintText(PowerInputText(TEXT("Eingang suchen: Schwefel, Kohle, Rohöl …"),TEXT("Find input: sulfur, coal, crude oil …")))
        .OnTextChanged(this,&SSFPPlannerWindow::FilterPowerSupplies) ]
      + SVerticalBox::Slot().AutoHeight().Padding(0,3)
      [ SNew(SHorizontalBox)
        + SHorizontalBox::Slot().FillWidth(1)
        [ SAssignNew(PowerSupplyCombo,SComboBox<TSharedPtr<FSFPProductOption>>).ComboBoxStyle(&SFPPlannerStyle::Combo())
          .OptionsSource(&PowerSupplyOptions).MaxListHeight(260)
          .OnGenerateWidget_Lambda([](TSharedPtr<FSFPProductOption> Item){return StaticCastSharedRef<SWidget>(SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text(Item.IsValid()?FText::FromString(SFPLocalization::GameName(Item->ClassPath,Item->DisplayName)):FText::GetEmpty()));})
          .OnSelectionChanged_Lambda([this](TSharedPtr<FSFPProductOption> Item,ESelectInfo::Type){SelectedPowerSupply=Item;})
          [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text_Lambda([this](){return SelectedPowerSupply.IsValid()?FText::FromString(SFPLocalization::GameName(SelectedPowerSupply->ClassPath,SelectedPowerSupply->DisplayName)):PowerInputText(TEXT("Eingang auswählen"),TEXT("Select input"));}) ] ]
        + SHorizontalBox::Slot().AutoWidth().Padding(4,0)
        [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(PowerInputText(TEXT("Hinzufügen"),TEXT("Add")))
          .IsEnabled_Lambda([this](){return SelectedPowerSupply.IsValid() && PowerSupplies.Num()<32;})
          .OnClicked_Lambda([this](){
            if(!SelectedPowerSupply.IsValid() || PowerSupplies.Num()>=32) return FReply::Handled();
            auto Row=MakeShared<FSFPPlanSupply>();Row->ItemClassPath=SelectedPowerSupply->ClassPath;Row->DisplayName=SelectedPowerSupply->DisplayName;Row->Form=SelectedPowerSupply->Form;Row->RatePerLine=0;
            for(const auto& Existing:PowerSupplies) if(Existing->ItemClassPath==Row->ItemClassPath){Row->SupplementRecipeClassPath=Existing->SupplementRecipeClassPath;break;}
            PowerSupplies.Add(Row);bPowerInputsDirty=true;bCarryCurrentPlanProgress=false;RefreshPowerSupplyRows();return FReply::Handled();}) ] ]
      + SVerticalBox::Slot().AutoHeight().Padding(0,4)
      [ SNew(SBox).MaxDesiredHeight(220)
        [ SNew(SScrollBox)+SScrollBox::Slot()[SAssignNew(PowerSupplyRows,SVerticalBox)] ] ]
      + SVerticalBox::Slot().AutoHeight().Padding(0,4)
      [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text_Lambda([this](){
          TMap<FString,double> Totals;TMap<FString,FString> Labels;
          for(const auto& R:PowerSupplies){Totals.FindOrAdd(R->ItemClassPath)+=R->Lines*R->RatePerLine;Labels.Add(R->ItemClassPath,SFPLocalization::GameName(R->ItemClassPath,R->DisplayName)+TEXT(" [")+PowerInputUnit(R->Form)+TEXT("]"));}
          TArray<FString> Keys;Totals.GetKeys(Keys);Keys.Sort();
          FString Text=SFPLocalization::Select(TEXT("Gesamteingänge:"),TEXT("Total inputs:"));
          for(const auto& Key:Keys) Text+=TEXT("\n")+Labels[Key]+TEXT(": ")+FSFPNumberFormatting::Decimal(Totals[Key],3);
          return FText::FromString(Text);
      }) ]
      + SVerticalBox::Slot().AutoHeight().Padding(0,4)
      [ SNew(SCheckBox).Style(&SFPPlannerStyle::Check())
        .IsChecked_Lambda([this](){return bPowerAllowAdditionalInputs?ECheckBoxState::Checked:ECheckBoxState::Unchecked;})
        .OnCheckStateChanged_Lambda([this](ECheckBoxState State){bPowerAllowAdditionalInputs=State==ECheckBoxState::Checked;bPowerInputsDirty=true;bCarryCurrentPlanProgress=false;})
        [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true)
          .Text(PowerInputText(TEXT("Weitere Rohstoffe unbegrenzt zulassen (werden separat ausgewiesen)"),TEXT("Allow unlimited additional raw materials (listed separately)"))) ] ]
      + SVerticalBox::Slot().AutoHeight()
      [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true)
        .Text(PowerInputText(TEXT("Ohne Haken dürfen keine weiteren externen Rohstoffe fehlen. Generator, Brennstoff, Rezepte und Reserve unten auswählen; danach Maximum berechnen."),TEXT("Without this option, all external materials must be covered. Choose generator, fuel, recipes and reserve below, then calculate the maximum."))) ]
    ];
}

void SSFPPlannerWindow::FilterPowerSupplies(const FText& Search)
{
    const FString Query=Search.ToString().TrimStartAndEnd();PowerSupplyOptions.Reset();
    if(Solver.IsValid()) for(const auto& Item:Solver->GetProducts())
        if(Item.IsValid() && (Query.IsEmpty() || (SFPLocalization::GameName(Item->ClassPath,Item->DisplayName)+Item->DisplayName+Item->ClassPath).Contains(Query,ESearchCase::IgnoreCase))) PowerSupplyOptions.Add(Item);
    if(PowerSupplyCombo.IsValid()) PowerSupplyCombo->RefreshOptions();
}

void SSFPPlannerWindow::RefreshPowerSupplyRows()
{
    if(!PowerSupplyRows.IsValid()) return;
    PowerSupplyRows->ClearChildren();
    TSet<FString> ShownRecipeSelectors;
    for(const auto& Row:PowerSupplies)
    {
        PowerSupplyRows->AddSlot().AutoHeight().Padding(0,3)
        [ SNew(SVerticalBox)
          + SVerticalBox::Slot().AutoHeight()
          [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text_Lambda([Row](){return FText::FromString(SFPLocalization::GameName(Row->ItemClassPath,Row->DisplayName));}) ]
          + SVerticalBox::Slot().AutoHeight()
          [ SNew(SHorizontalBox)
            + SHorizontalBox::Slot().AutoWidth()
            [ SNew(SBox).WidthOverride(55)[SNew(SNumericEntryBox<int32>).EditableTextBoxStyle(&SFPPlannerStyle::Input()).MinValue(1).MaxValue(1000)
              .Value_Lambda([Row]()->TOptional<int32>{return Row->Lines;})
              .OnValueChanged_Lambda([this,Row](int32 V){Row->Lines=FMath::Clamp(V,1,1000);bPowerInputsDirty=true;bCarryCurrentPlanProgress=false;})] ]
            + SHorizontalBox::Slot().AutoWidth()[SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).Text(FText::FromString(TEXT(" × ")))]
            + SHorizontalBox::Slot().AutoWidth()
            [ SNew(SBox).WidthOverride(100)[SNew(SNumericEntryBox<double>).EditableTextBoxStyle(&SFPPlannerStyle::Input()).MinValue(0).MaxValue(1000000)
              .Value_Lambda([Row]()->TOptional<double>{return Row->RatePerLine;})
              .OnValueChanged_Lambda([this,Row](double V){if(FMath::IsFinite(V)){Row->RatePerLine=FMath::Clamp(V,0.0,1000000.0);bPowerInputsDirty=true;bCarryCurrentPlanProgress=false;}})] ]
            + SHorizontalBox::Slot().FillWidth(1).Padding(5,0)
            [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text_Lambda([Row](){return FText::FromString(PowerInputUnit(Row->Form)+TEXT(" = ")+FSFPNumberFormatting::Decimal(Row->Lines*Row->RatePerLine)+TEXT(" ")+PowerInputUnit(Row->Form));}) ]
            + SHorizontalBox::Slot().AutoWidth()
            [ SNew(SButton).ButtonStyle(&SFPPlannerStyle::Button()).Text(FText::FromString(TEXT("×")))
              .ToolTipText(PowerInputText(TEXT("Eingang entfernen"),TEXT("Remove input")))
              .OnClicked_Lambda([this,Row](){PowerSupplies.Remove(Row);bPowerInputsDirty=true;bCarryCurrentPlanProgress=false;RefreshPowerSupplyRows();return FReply::Handled();}) ]
          ] ];
        if(ShownRecipeSelectors.Contains(Row->ItemClassPath)) continue;
        ShownRecipeSelectors.Add(Row->ItemClassPath);
        auto Choices=MakeShared<TArray<TSharedPtr<FSFPRecipeOption>>>();
        if(Solver.IsValid()) Solver->GetRecipeOptionsForItemPath(Row->ItemClassPath,bOnlyAvailable,Choices.Get());
        Choices->RemoveAll([](const TSharedPtr<FSFPRecipeOption>& Choice){return !Choice.IsValid() || Choice->Category==TEXT("Direktabbau / Förderung");});
        auto None=MakeShared<FSFPRecipeOption>();
        None->DisplayName=SFPLocalization::Select(TEXT("Nur vorhandene Menge"),TEXT("Supplied amount only"));
        Choices->Insert(None,0);
        PowerSupplyRows->AddSlot().AutoHeight().Padding(0,2)
        [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true)
          .Text(PowerInputText(TEXT("Zusätzlich herstellen (optional, für alle Zeilen dieses Materials)"),TEXT("Additional production (optional, applies to all rows of this material)"))) ];
        PowerSupplyRows->AddSlot().AutoHeight().Padding(0,0,0,8)
        [ SNew(SComboBox<TSharedPtr<FSFPRecipeOption>>).ComboBoxStyle(&SFPPlannerStyle::Combo())
          .OptionsSource(&Choices.Get()).MaxListHeight(260)
          .OnGenerateWidget_Lambda([](TSharedPtr<FSFPRecipeOption> Choice){
              const FString Label=Choice.IsValid()?Choice->DisplayName+(Choice->MachineName.IsEmpty()?FString():TEXT(" · ")+Choice->MachineName):FString();
              return StaticCastSharedRef<SWidget>(SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text(FText::FromString(Label)));})
          .OnSelectionChanged_Lambda([this,Row,Choices](TSharedPtr<FSFPRecipeOption> Choice,ESelectInfo::Type Info){
              if(Info==ESelectInfo::Direct || !Choice.IsValid()) return;
              for(const auto& Other:PowerSupplies) if(Other->ItemClassPath==Row->ItemClassPath) Other->SupplementRecipeClassPath=Choice->RecipeClassPath;
              bPowerInputsDirty=true;bCarryCurrentPlanProgress=false;})
          [ SNew(STextBlock).TextStyle(&SFPPlannerStyle::Body()).AutoWrapText(true).Text_Lambda([Row,Choices](){
              const auto* Match=Choices->FindByPredicate([Row](const TSharedPtr<FSFPRecipeOption>& C){return C.IsValid() && C->RecipeClassPath==Row->SupplementRecipeClassPath;});
              if(!Match) return PowerInputText(TEXT("Rezept nicht verfügbar – neu auswählen"),TEXT("Recipe unavailable – select again"));
              return FText::FromString((*Match)->DisplayName+((*Match)->MachineName.IsEmpty()?FString():TEXT(" · ")+(*Match)->MachineName));}) ] ];
    }
}

FReply SSFPPlannerWindow::HandleCalculatePowerFromInputs()
{
    auto Fail=[this](const FString& Message){PowerCalculationError=Message;StatusText=Message;return FReply::Handled();};
    if(bSharedPlanRequestPending) return FReply::Handled();
    if(!Solver.IsValid() || !SelectedPowerGenerator.IsValid() || !SelectedPowerFuel.IsValid() || !SelectedConveyor.IsValid() || !SelectedConveyorLift.IsValid())
        return Fail(SFPLocalization::Select(TEXT("Generator, Brennstoff und Transport auswählen."),TEXT("Select generator, fuel and transport.")));
    if(SelectedPowerGenerator->ClassPath.IsEmpty() || SelectedPowerFuel->ClassPath.IsEmpty())
        return Fail(SFPLocalization::Select(TEXT("Einen konkreten Generator und Brennstoff auswählen."),TEXT("Select a specific generator and fuel.")));
    if(PowerSupplies.IsEmpty()) return Fail(SFPLocalization::Select(TEXT("Mindestens einen vorhandenen Eingang hinzufügen."),TEXT("Add at least one available input.")));
    TMap<FString,double> Limits;
    for(const auto& Row:PowerSupplies)
    {
        if(!Row.IsValid()) return Fail(SFPLocalization::Translate(TEXT("Ungültiger Eingang")));
        const double Total=SFPPowerInputCapacity::LineTotal(Row->Lines,Row->RatePerLine);
        if(!FMath::IsFinite(Total) || Row->ItemClassPath.IsEmpty()) return Fail(SFPLocalization::Select(TEXT("Ungültige Eingangsmenge."),TEXT("Invalid input rate.")));
        Limits.FindOrAdd(Row->ItemClassPath)+=Total;
    }
    FSFPPowerPlanRequest Request;
    Request.SuppliedInputRates=Limits;Request.bEnforceInputLimits=false;
    Request.ReservePercent=PowerReservePercent;Request.bOnlyAvailable=bOnlyAvailable;
    Request.GeneratorClassPath=SelectedPowerGenerator->ClassPath;Request.FuelClassPath=SelectedPowerFuel->ClassPath;
    Request.GeneratorClockPercent=PowerGeneratorClockPercent;Request.PassiveAlienPowerAugmenters=PassiveAlienPowerAugmenters;Request.FueledAlienPowerAugmenters=FueledAlienPowerAugmenters;
    Request.RecipeOverrides=RecipeOverrides;Request.MachineSettings=MachineSettingsOverrides;
    TMap<FString,FString> Supplements;
    for(const auto& Row:PowerSupplies)
    {
        if(Row->SupplementRecipeClassPath.IsEmpty()) continue;
        if(const auto* Existing=Supplements.Find(Row->ItemClassPath))
            if(*Existing!=Row->SupplementRecipeClassPath) return Fail(PowerInputText(TEXT("Widersprüchliche Ergänzungsrezepte für dasselbe Material."),TEXT("Conflicting additional recipes for the same material.")).ToString());
        TArray<TSharedPtr<FSFPRecipeOption>> Available;
        Solver->GetRecipeOptionsForItemPath(Row->ItemClassPath,bOnlyAvailable,Available);
        if(!Available.ContainsByPredicate([Row](const TSharedPtr<FSFPRecipeOption>& C){return C.IsValid() && C->Category!=TEXT("Direktabbau / Förderung") && C->RecipeClassPath==Row->SupplementRecipeClassPath;}))
            return Fail(PowerInputText(TEXT("Gewähltes Ergänzungsrezept ist nicht verfügbar: "),TEXT("Selected additional recipe is unavailable: ")).ToString()+Row->DisplayName);
        Supplements.Add(Row->ItemClassPath,Row->SupplementRecipeClassPath);
        Request.SupplementedInputPaths.Add(Row->ItemClassPath);
        Request.RecipeOverrides.Add(Row->ItemClassPath,Row->SupplementRecipeClassPath);
    }
    // Delivered inputs replace extraction. Do not allocate world deposits here.
    Request.EstimatedConnectionLengthMeters=EstimatedConnectionLengthMeters;
    Request.SelectedConveyorClassPath=SelectedConveyor->Tier.ClassPath;Request.SelectedConveyorLiftClassPath=SelectedConveyorLift->Tier.ClassPath;
    Request.SelectedPipelineClassPath=SelectedPipeline.IsValid()?SelectedPipeline->Tier.ClassPath:FString();
    TSharedPtr<FSFPPlanResult> Best;
    FString SolverError;TArray<FString> Missing;TArray<FString> MissingObserved;
    const auto Search=SFPPowerInputCapacity::Maximize([&](double MW){
        Request.TargetNetPowerMW=MW;
        auto Trial=MakeShared<FSFPPlanResult>(Solver->SolvePower(Request));
        if(!Trial->bSuccess){SolverError=Trial->ErrorMessage;return SFPPowerInputCapacity::Probe::Failed;}
        if(!FMath::IsFinite(Trial->NetPowerMW) || Trial->SelectedGeneratorClassPath!=Request.GeneratorClassPath || Trial->SelectedFuelClassPath!=Request.FuelClassPath)
        {SolverError=SFPLocalization::Select(TEXT("Ungültiges Ergebnis der Stromberechnung."),TEXT("Invalid power calculation result."));return SFPPowerInputCapacity::Probe::Failed;}
        for(const auto& N:Trial->Nodes)
            if(N.Type==ESFPPlanNodeType::Machine && N.RatePerMinute>1e-5)
                if(const auto* Expected=Supplements.Find(N.ProducedItemClassPath))
                    if(N.RecipeClassPath!=*Expected){SolverError=PowerInputText(TEXT("Das gewählte Ergänzungsrezept konnte nicht verwendet werden."),TEXT("The selected additional recipe could not be used.")).ToString();return SFPPowerInputCapacity::Probe::Failed;}
        TMap<FString,double> Used;Missing.Reset();
        for(const auto& Node:Trial->Nodes)
            if(Node.Type==ESFPPlanNodeType::Source || Node.Type==ESFPPlanNodeType::Cycle)
            {
                Used.FindOrAdd(Node.ClassPath)+=Node.RatePerMinute;
                if(!Limits.Contains(Node.ClassPath) && Node.RatePerMinute>1e-5) Missing.AddUnique(Node.Title);
            }
        if(!Missing.IsEmpty()) MissingObserved=Missing;
        if(!bPowerAllowAdditionalInputs && !Missing.IsEmpty()) return SFPPowerInputCapacity::Probe::Exceeds;
        for(const auto& Limit:Limits) if(!SFPPowerInputCapacity::Fits(Used.FindRef(Limit.Key),Limit.Value)) return SFPPowerInputCapacity::Probe::Exceeds;
        Best=Trial;return SFPPowerInputCapacity::Probe::Fits;
    });
    if(Search.Failed) return Fail(SFPLocalization::Select(TEXT("Maximum nicht bestätigt: "),TEXT("Maximum not confirmed: "))+SolverError);
    if(!Best.IsValid() || Search.MW<0.1 || (Best->BuiltGeneratorCount<=0 && PassiveAlienPowerAugmenters+FueledAlienPowerAugmenters==0))
        return Fail(MissingObserved.IsEmpty()?SFPLocalization::Select(TEXT("Mit diesen Eingängen ist keine positive Nettoleistung möglich."),TEXT("These inputs cannot support positive net power."))
            :SFPLocalization::Select(TEXT("Weitere Eingänge erforderlich: "),TEXT("Additional inputs required: "))+FString::Join(MissingObserved,TEXT(", ")));
    Best->bPowerFromInputs=true;Best->bPowerAllowAdditionalInputs=bPowerAllowAdditionalInputs;
    Best->bEnforceSupplyLimits=true;Best->bInputFeasible=true;
    Best->Supplies.Reset();for(const auto& Row:PowerSupplies) Best->Supplies.Add(*Row);
    Best->bMaximumPowerSearchCapped=Search.Capped;
    // Persist quantities and class paths, not a language-specific result report.
    Best->ErrorMessage.Reset();
    ApplyPlanToUI(Best);MachineGuidanceState=2;bCarryCurrentPlanProgress=false;
    bSharedPlanContentDirty=bSharedPlanMode && !ActiveSharedPlanFileName.IsEmpty();
    PowerCalculationError.Reset();bPowerInputsDirty=false;
    StatusText=SFPLocalization::Select(TEXT("Eingangsbasierte Stromplanung berechnet: "),TEXT("Input-based power plan calculated: "))+FSFPNumberFormatting::Decimal(Best->RequestedNetPowerMW,2)+TEXT(" MW");
    PersistCurrentPlan(false);return FReply::Handled();
}

FString SSFPPlannerWindow::BuildPowerInputReport(const FSFPPlanResult& Plan) const
{
    TMap<FString,double> Used;
    for (const auto& N:Plan.Nodes)
        if(N.Type==ESFPPlanNodeType::Source || N.Type==ESFPPlanNodeType::Cycle)
            Used.FindOrAdd(N.ClassPath)+=N.RatePerMinute;
    TMap<FString,FString> Names,Forms,Supplements;
    for(const auto& Row:Plan.Supplies)
    {
        Names.Add(Row.ItemClassPath,SFPLocalization::GameName(Row.ItemClassPath,Row.DisplayName));
        Forms.Add(Row.ItemClassPath,Row.Form);
        if(!Row.SupplementRecipeClassPath.IsEmpty()) Supplements.Add(Row.ItemClassPath,Row.SupplementRecipeClassPath);
    }
    FString Report=SFPLocalization::Select(TEXT("MAXIMUM AUS MEINEN EINGÄNGEN\n"),TEXT("MAXIMUM FROM MY INPUTS\n"));
    Report+=SFPLocalization::Select(TEXT("Gewählte Rezeptkette; Eigenverbrauch und Reserve berücksichtigt.\n"),TEXT("Selected recipe chain; self-consumption and reserve included.\n"));
    if(Plan.bMaximumPowerSearchCapped) Report+=SFPLocalization::Select(TEXT("Suchgrenze erreicht: kein endliches Maximum bestätigt.\n"),TEXT("Search ceiling reached: no finite maximum confirmed.\n"));
    TArray<FString> Keys;Plan.SuppliedInputRates.GetKeys(Keys);Keys.Sort();
    double HighestRatio=-1;FString Bottleneck;
    for(const auto& Key:Keys)
    {
        const auto* Edge=Plan.Edges.FindByPredicate([&](const FSFPPlanEdge& E){return E.ItemClassPath==Key;});
        if(!Names.Contains(Key)) Names.Add(Key,SFPLocalization::GameName(Key,Edge?Edge->ItemName:Key));
        if(!Forms.Contains(Key)) Forms.Add(Key,Edge?Edge->Form:FString());
        const double Rate=Used.FindRef(Key),Available=Plan.SuppliedInputRates.FindRef(Key);
        Report+=Names[Key]+TEXT(": ")+FSFPNumberFormatting::Decimal(Rate,3)+TEXT(" / ")+FSFPNumberFormatting::Decimal(Available,3)+TEXT(" ")+PowerInputUnit(Forms[Key]);
        Report+=SFPLocalization::Select(TEXT("; Rest: "),TEXT("; remaining: "))+FSFPNumberFormatting::Decimal(FMath::Max(0.0,Available-Rate),3)+TEXT("\n");
        if(const auto* Recipe=Supplements.Find(Key))
        {
            double Produced=0;
            for(const auto& N:Plan.Nodes) if(N.Type==ESFPPlanNodeType::Machine && N.ProducedItemClassPath==Key && N.RecipeClassPath==*Recipe) Produced+=N.RatePerMinute;
            Report+=SFPLocalization::Select(TEXT("  Zusätzlich hergestellt: "),TEXT("  Additional production: "))+FSFPNumberFormatting::Decimal(Produced,3)+TEXT(" ")+PowerInputUnit(Forms[Key])+TEXT("\n");
        }
        const double Ratio=Available>0?Rate/Available:0;
        if(!Supplements.Contains(Key) && Ratio>HighestRatio){HighestRatio=Ratio;Bottleneck=Names[Key];}
    }
    if(!Plan.bMaximumPowerSearchCapped && HighestRatio>0) Report+=SFPLocalization::Select(TEXT("Am stärksten ausgelasteter Eingang: "),TEXT("Most utilized input: "))+Bottleneck+TEXT("\n");
    for(const auto& Pair:Used) if(!Plan.SuppliedInputRates.Contains(Pair.Key) && Pair.Value>1e-5)
    {
        const auto* Edge=Plan.Edges.FindByPredicate([&](const FSFPPlanEdge& E){return E.ItemClassPath==Pair.Key;});
        Report+=SFPLocalization::Select(TEXT("Zusätzlich erforderlich: "),TEXT("Additional supply required: "))+SFPLocalization::GameName(Pair.Key,Edge?Edge->ItemName:Pair.Key)+TEXT(" ")+FSFPNumberFormatting::Decimal(Pair.Value,3)+TEXT(" ")+PowerInputUnit(Edge?Edge->Form:FString())+TEXT("\n");
    }
    const auto Minimum=GetPowerGeneratorMinClockPercent();
    if(Plan.PartialGeneratorClockPercent>0 && Plan.PartialGeneratorClockPercent<(Minimum.IsSet()?Minimum.GetValue():1.0)-1e-6)
        Report+=SFPLocalization::Select(TEXT("Hinweis: Der Restgenerator liegt unter dem Mindesttakt; kontinuierlicher Betrieb ist so nicht exakt einstellbar.\n"),TEXT("Note: the last generator is below its minimum clock; this cannot be configured exactly for continuous operation.\n"));
    return Report;
}
