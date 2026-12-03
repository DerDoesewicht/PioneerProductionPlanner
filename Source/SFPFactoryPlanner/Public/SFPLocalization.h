#pragma once

#include "CoreMinimal.h"

/**
 * Lightweight runtime localization for the Slate-only planner UI.
 * Game descriptor names are resolved in the current culture; UI catalogs are separate.
 */
namespace SFPLocalization
{
	SFPFACTORYPLANNER_API bool IsGerman();
    SFPFACTORYPLANNER_API FString Language();
	SFPFACTORYPLANNER_API FString GameName(const FString& ClassPath, const FString& StoredName);
	SFPFACTORYPLANNER_API FString Select(const TCHAR* German, const TCHAR* English);
	SFPFACTORYPLANNER_API FString Translate(const FString& Source);
	SFPFACTORYPLANNER_API FText Text(const FString& Source);
	SFPFACTORYPLANNER_API FText Text(const TCHAR* Source);
}
