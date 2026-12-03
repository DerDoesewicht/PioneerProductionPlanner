#pragma once
#include "CoreMinimal.h"
#include "SFPPlannerTypes.h"
#include "SFPBuildChecklistTypes.h"
class AFGPlayerController;
class SWidget;

/** Local checklist session. Server observations never mutate shared server plans. */
class SFPFACTORYPLANNER_API FSFPBuildChecklist
{
public:
    static void Startup();
    static void Shutdown();
    static void ClearActiveProject(AFGPlayerController* Player);
    static void Attach(AFGPlayerController* Player, const TSharedPtr<FSFPPlanResult>& Plan);
    static TSharedPtr<FSFPPlanResult> ActivePlan(AFGPlayerController* Player);
    static TSharedRef<SWidget> Controls(AFGPlayerController* Player);
    static int32 Required(const FSFPPlanNode& Node);
    static int32 Done(const FSFPPlanNode& Node);
    static void SetDone(FSFPPlanNode& Node, int32 Desired);
    static void Changed(AFGPlayerController* Player);
    static void PublishGraphOrder(const FSFPPlanResult* Plan, const TMap<int32, FVector2D>& Positions);
    static bool StepHUDPage(AFGPlayerController* Player, int32 Direction, bool bRequireGameInput = true);
    static FText HUDPageText(AFGPlayerController* Player);
    static void Receive(AFGPlayerController* Player, int32 RequestId,
        const TArray<int32>& Counts, const FString& Error);
};
