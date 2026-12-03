#pragma once
#include "CoreMinimal.h"
#include "SFPBuildChecklistTypes.generated.h"

USTRUCT()
struct FSFPBuildQuery
{
    GENERATED_BODY()
    UPROPERTY() FString ClassPath;
    UPROPERTY() FString RecipeClassPath;
    UPROPERTY() FString ResourceClassPath;
    UPROPERTY() int32 Purity = -1;
    UPROPERTY() int32 Required = 0;
    UPROPERTY() bool bIncludeExisting = false;
};
