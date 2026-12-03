#include "SFPLocalization.h"
#include "SFPLocalizationCore.h"
#include "Internationalization/Internationalization.h"
#include "Internationalization/Culture.h"
#include "Resources/FGItemDescriptor.h"
#include "Buildables/FGBuildable.h"
#include "FGRecipe.h"
#include "UObject/SoftObjectPath.h"

namespace
{
    FString CurrentPlannerCulture()
    {
        return FInternationalization::Get().GetCurrentLanguage()->GetName();
    }
}

FString SFPLocalization::Language() { return CurrentPlannerCulture(); }

bool SFPLocalization::IsGerman()
{
    return SFPLocalizationCore::LanguageIndex(TCHAR_TO_UTF8(*CurrentPlannerCulture())) == 0;
}

FString SFPLocalization::Select(const TCHAR* German, const TCHAR* English)
{
    const std::string Result = SFPLocalizationCore::Select(
        TCHAR_TO_UTF8(German ? German : TEXT("")),
        TCHAR_TO_UTF8(English ? English : TEXT("")),
        TCHAR_TO_UTF8(*CurrentPlannerCulture()));
    return UTF8_TO_TCHAR(Result.c_str());
}

FString SFPLocalization::Translate(const FString& Source)
{
    // Keep the language in the cache key: changing the game language must not
    // reuse an English report or a previously translated label.
    static TMap<FString, FString> Cache;
    static FString CachedCulture;
    const FString Culture = CurrentPlannerCulture();
    if (CachedCulture != Culture) { Cache.Reset(); CachedCulture = Culture; }
    if (const FString* Existing = Cache.Find(Source)) return *Existing;
    const std::string Result = SFPLocalizationCore::Translate(
        TCHAR_TO_UTF8(*Source), TCHAR_TO_UTF8(*Culture));
    const FString Text(UTF8_TO_TCHAR(Result.c_str()));
    if (Cache.Num() >= 2048) Cache.Reset();
    Cache.Add(Source, Text);
    return Text;
}

FText SFPLocalization::Text(const FString& Source)
{
    return FText::FromString(Translate(Source));
}

FText SFPLocalization::Text(const TCHAR* Source)
{
    return Text(Source ? FString(Source) : FString());
}

FString SFPLocalization::GameName(const FString& ClassPath, const FString& StoredName)
{
    if (!ClassPath.IsEmpty() && !ClassPath.StartsWith(TEXT("SFP.")))
    {
        UClass* Class = FSoftClassPath(ClassPath).ResolveClass();
        if (IsValid(Class))
        {
            FText Name;
            if (Class->IsChildOf(UFGItemDescriptor::StaticClass()))
                Name = UFGItemDescriptor::GetItemName(TSubclassOf<UFGItemDescriptor>(Class));
            else if (Class->IsChildOf(UFGRecipe::StaticClass()))
                Name = UFGRecipe::GetRecipeName(TSubclassOf<UFGRecipe>(Class));
            else if (const AFGBuildable* Buildable = Cast<AFGBuildable>(Class->GetDefaultObject()))
                Name = Buildable->mDisplayName;
            // Native FText retains the game's own localization identity. Do not
            // run third-party item names through a generic word replacement.
            if (!Name.IsEmpty()) return Name.ToString();
        }
    }
    return StoredName;
}
