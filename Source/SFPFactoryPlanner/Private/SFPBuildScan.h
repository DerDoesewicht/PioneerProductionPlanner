#pragma once
#include "CoreMinimal.h"
#include "SFPBuildChecklistTypes.h"
class AFGPlayerController;
namespace SFPBuildScan
{
void Start(AFGPlayerController* Player, const FString& ProjectId, bool bCaptureBaseline, const FVector& Center, float RadiusMeters,
    const TArray<FSFPBuildQuery>& Queries, TFunction<void(const TArray<int32>&, const FString&)> Complete);
void Shutdown();
}
