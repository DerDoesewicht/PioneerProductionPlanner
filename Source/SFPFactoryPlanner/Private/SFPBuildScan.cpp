#include "SFPBuildScan.h"
#include "Buildables/FGBuildableFactory.h"
#include "Containers/Ticker.h"
#include "EngineUtils.h"
#include "FGPlayerController.h"
#include "UObject/UnrealType.h"
#include "HAL/PlatformTime.h"
#include "SFPBuildProjectPolicy.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerState.h"
#include "Dom/JsonObject.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Misc/SecureHash.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

namespace
{
UObject* ObjectValue(const UObject* Object, const TCHAR* Name)
{
    if (!IsValid(Object)) return nullptr;
    const auto* Property = CastField<FObjectPropertyBase>(Object->GetClass()->FindPropertyByName(Name));
    return Property ? Property->GetObjectPropertyValue_InContainer(Object) : nullptr;
}
int32 PurityValue(const UObject* Object)
{
    if (!IsValid(Object)) return -1;
    const auto* Property = Object->GetClass()->FindPropertyByName(TEXT("mPurity"));
    if (!Property) return -1;
    const void* Ptr = Property->ContainerPtrToValuePtr<void>(Object);
    if (const auto* Enum = CastField<FEnumProperty>(Property))
        return static_cast<int32>(Enum->GetUnderlyingProperty()->GetSignedIntPropertyValue(Ptr));
    if (const auto* Number = CastField<FNumericProperty>(Property))
        return static_cast<int32>(Number->GetSignedIntPropertyValue(Ptr));
    return -1;
}
// Baselines live on the authority, privately keyed by player and project. RPCs
// carry only the project id; large factories do not resend actor lists every scan.
constexpr int32 MaxBaselineActors = 100000;
struct FBuildProject
{
    FVector Center = FVector::ZeroVector;
    double RadiusMeters = 500;
    TSet<FString> ExistingActors;
};
TMap<FString, TSharedPtr<FBuildProject>> ProjectCache;
FString ActorIdentity(const AActor* Actor)
{
    // Actor save name plus class and centimetre position avoids treating another
    // nearby instance as the same machine. Names are checked across save/load in the game test.
    const FVector P = Actor->GetActorLocation();
    return FMD5::HashAnsiString(*FString::Printf(TEXT("%s|%s|%.0f|%.0f|%.0f"),
        *Actor->GetPathName(), *Actor->GetClass()->GetPathName(), P.X, P.Y, P.Z));
}
FString ProjectFile(AFGPlayerController* Player, const FString& Id)
{
    if (!Player->PlayerState) return FString();
    FString Owner = Player->PlayerState->GetUniqueId().ToString();
    if (Owner.IsEmpty() || Owner == TEXT("INVALID")) Owner = TEXT("name:") + Player->PlayerState->GetPlayerName();
    if (Owner == TEXT("name:")) return FString();
    const FString Scope = FMD5::HashAnsiString(*(Owner + TEXT("|") + Player->GetWorld()->GetMapName()));
    return FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("PioneerProductionPlanner"), TEXT("BuildProjects"), Scope, Id + TEXT(".json"));
}
bool StoreProject(const FString& Path, const FBuildProject& Project)
{
    TSharedPtr<FJsonObject> Root = MakeShared<FJsonObject>();
    Root->SetNumberField(TEXT("schema"), 1);
    Root->SetNumberField(TEXT("x"), Project.Center.X);
    Root->SetNumberField(TEXT("y"), Project.Center.Y);
    Root->SetNumberField(TEXT("z"), Project.Center.Z);
    Root->SetNumberField(TEXT("radius"), Project.RadiusMeters);
    TArray<TSharedPtr<FJsonValue>> Values;
    Values.Reserve(Project.ExistingActors.Num());
    for (const auto& Key : Project.ExistingActors) Values.Add(MakeShared<FJsonValueString>(Key));
    Root->SetArrayField(TEXT("existing"), Values);
    FString Json;
    auto Writer = TJsonWriterFactory<>::Create(&Json);
    if (!FJsonSerializer::Serialize(Root.ToSharedRef(), Writer)) return false;
    if (!IFileManager::Get().MakeDirectory(*FPaths::GetPath(Path), true)) return false;
    const FString Temp = Path + TEXT(".tmp");
    if (!FFileHelper::SaveStringToFile(Json, *Temp)) return false;
    return IFileManager::Get().Move(*Path, *Temp, true, true);
}
TSharedPtr<FBuildProject> ReadProject(const FString& Path)
{
    if (IFileManager::Get().FileSize(*Path) > 8 * 1024 * 1024) return nullptr;
    FString Json;
    if (!FFileHelper::LoadFileToString(Json, *Path)) return nullptr;
    TSharedPtr<FJsonObject> Root;
    auto Reader = TJsonReaderFactory<>::Create(Json);
    if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid()) return nullptr;
    auto Project = MakeShared<FBuildProject>();
    double Schema = 0;
    const TArray<TSharedPtr<FJsonValue>>* Values = nullptr;
    if (!Root->TryGetNumberField(TEXT("schema"), Schema) || Schema != 1
        || !Root->TryGetNumberField(TEXT("x"), Project->Center.X)
        || !Root->TryGetNumberField(TEXT("y"), Project->Center.Y)
        || !Root->TryGetNumberField(TEXT("z"), Project->Center.Z)
        || !Root->TryGetNumberField(TEXT("radius"), Project->RadiusMeters)
        || !Root->TryGetArrayField(TEXT("existing"), Values) || Values->Num() > MaxBaselineActors
        || Project->Center.ContainsNaN() || !FMath::IsFinite(Project->RadiusMeters)) return nullptr;
    for (const auto& Value : *Values)
    {
        FString Key;
        FGuid Hash;
        if (!Value.IsValid() || !Value->TryGetString(Key) || !FGuid::ParseExact(Key, EGuidFormats::Digits, Hash)) return nullptr;
        Project->ExistingActors.Add(Key);
    }
    return Project;
}
void CacheProject(const FString& Path, const TSharedPtr<FBuildProject>& Project)
{
    if (ProjectCache.Num() >= 16 && !ProjectCache.Contains(Path))
    {
        auto It = ProjectCache.CreateIterator();
        if (It) It.RemoveCurrent();
    }
    ProjectCache.Add(Path, Project);
}
struct FScan
{
    TWeakObjectPtr<AFGPlayerController> Player;
    TWeakObjectPtr<UWorld> World;
    FVector Center;
    FString ProjectPath;
    TSharedPtr<FBuildProject> Project;
    bool bCapture = false;
    FString Error;
    double RadiusSquared = 0;
    TArray<FSFPBuildQuery> Queries;
    TMap<FString, TArray<int32>> QueriesByClass;
    TArray<int32> Counts;
    TUniquePtr<TActorIterator<AFGBuildableFactory>> Iterator;
    TFunction<void(const TArray<int32>&, const FString&)> Complete;
};
TArray<FTSTicker::FDelegateHandle> ScanHandles;
TSet<TWeakObjectPtr<AFGPlayerController>> BusyPlayers;
}
void SFPBuildScan::Start(AFGPlayerController* Player, const FString& ProjectId, bool bCaptureBaseline, const FVector& Center, float RadiusMeters,
    const TArray<FSFPBuildQuery>& Queries, TFunction<void(const TArray<int32>&, const FString&)> Complete)
{
    if (!IsValid(Player) || !Player->HasAuthority() || !IsValid(Player->GetWorld())
        || Center.ContainsNaN() || !FMath::IsFinite(RadiusMeters) || RadiusMeters < 50 || RadiusMeters > 5000
        || (!bCaptureBaseline && Queries.IsEmpty()) || Queries.Num() > 512)
    { Complete({}, TEXT("Invalid build area or query limit (512).")); return; }
    for (const auto& Query : Queries)
        if (Query.ClassPath.Len() > 1024 || Query.RecipeClassPath.Len() > 1024 || Query.ResourceClassPath.Len() > 1024
            || Query.Required < 1 || Query.Required > 1000000 || Query.Purity < -1 || Query.Purity > 2)
        { Complete({}, TEXT("Invalid build query.")); return; }
    FGuid Guid;
    if (!FGuid::ParseExact(ProjectId, EGuidFormats::Digits, Guid))
    { Complete({}, TEXT("Start a build project first.")); return; }
    const FString Path = ProjectFile(Player, Guid.ToString(EGuidFormats::Digits));
    if (Path.IsEmpty()) { Complete({}, TEXT("Build project player identity is unavailable.")); return; }
    TSharedPtr<FBuildProject> Project;
    if (const auto* Cached = ProjectCache.Find(Path)) Project = *Cached;
    else if (IFileManager::Get().FileExists(*Path))
    {
        Project = ReadProject(Path);
        if (!Project.IsValid()) { Complete({}, TEXT("Build project baseline is damaged; start a new project.")); return; }
        CacheProject(Path, Project);
    }
    bool Capture = false;
    if (!Project.IsValid())
    {
        // Missing state never falls back to counting the entire neighbouring factory.
        if (!bCaptureBaseline) { Complete({}, TEXT("Build project baseline is missing on this server; start a new project.")); return; }
        if (!Player->GetPawn() || FVector::DistSquared(Center, Player->GetPawn()->GetActorLocation()) > FMath::Square(5000.0))
        { Complete({}, TEXT("Start the project at your current building location.")); return; }
        Project = MakeShared<FBuildProject>(); Project->Center = Center; Project->RadiusMeters = RadiusMeters; Capture = true;
    }
    if (!Project->Center.Equals(Center, 1.0) || !FMath::IsNearlyEqual(Project->RadiusMeters, static_cast<double>(RadiusMeters), 0.01))
    { Complete({}, TEXT("An active project has a fixed area. Start a new project to change it.")); return; }
    const TWeakObjectPtr<AFGPlayerController> PlayerKey(Player);
    if (BusyPlayers.Contains(PlayerKey)) { Complete({}, TEXT("Previous build scan is still running.")); return; }
    BusyPlayers.Add(PlayerKey);
    auto Scan = MakeShared<FScan>();
    Scan->ProjectPath = Path; Scan->Project = Project; Scan->bCapture = Capture;
    Scan->Player = Player; Scan->World = Player->GetWorld(); Scan->Center = Center;
    Scan->RadiusSquared = FMath::Square(static_cast<double>(RadiusMeters) * 100.0);
    Scan->Queries = Queries; Scan->Counts.Init(0, Queries.Num()); Scan->Complete = MoveTemp(Complete);
    for (int32 Index = 0; Index < Queries.Num(); ++Index)
        Scan->QueriesByClass.FindOrAdd(Queries[Index].ClassPath).Add(Index);
    Scan->Iterator = MakeUnique<TActorIterator<AFGBuildableFactory>>(Player->GetWorld());
    auto Handle = MakeShared<FTSTicker::FDelegateHandle>();
    *Handle = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([Scan, Handle](float)
    {
        if (!Scan->Player.IsValid() || !Scan->World.IsValid() || Scan->Player->GetWorld() != Scan->World.Get())
        { BusyPlayers.Remove(Scan->Player); ScanHandles.Remove(*Handle); return false; }
        const double Deadline = FPlatformTime::Seconds() + 0.002;
        int32 Budget = 256;
        while (*Scan->Iterator && Budget-- > 0)
        {
            if (FPlatformTime::Seconds() >= Deadline) break;
            AFGBuildableFactory* Actor = **Scan->Iterator;
            ++(*Scan->Iterator);
            if (!IsValid(Actor) || Actor->IsActorBeingDestroyed()
                || FVector::DistSquared(Actor->GetActorLocation(), Scan->Center) > Scan->RadiusSquared) continue;
            const FString Identity = ActorIdentity(Actor);
            if (Scan->bCapture)
            {
                // Snapshot all existing factories, even with no recipe or with a different recipe.
                Scan->Project->ExistingActors.Add(Identity);
                if (Scan->Project->ExistingActors.Num() > MaxBaselineActors)
                { Scan->Error = TEXT("Build area contains more than 100000 existing factories; choose a smaller radius."); break; }
                continue;
            }
            const bool ExistedAtStart = Scan->Project->ExistingActors.Contains(Identity);
            const auto* Indices = Scan->QueriesByClass.Find(Actor->GetClass()->GetPathName());
            if (!Indices) continue;
            UObject* Recipe = ObjectValue(Actor, TEXT("mCurrentRecipe"));
            UObject* Resource = ObjectValue(Actor, TEXT("mExtractableResource"));
            if (!Resource) Resource = ObjectValue(Actor, TEXT("mResourceNode"));
            UObject* ResourceClass = ObjectValue(Resource, TEXT("mResourceClass"));
            for (int32 Index : *Indices)
            {
                const auto& Query = Scan->Queries[Index];
                if (!SFPBuildProjectPolicy::CanCount(Scan->bCapture, ExistedAtStart, Query.bIncludeExisting)) continue;
                if (Scan->Counts[Index] >= Query.Required) continue;
                if (!Query.RecipeClassPath.IsEmpty() && (!IsValid(Recipe) || Recipe->GetPathName() != Query.RecipeClassPath)) continue;
                if (!Query.ResourceClassPath.IsEmpty() && (!IsValid(ResourceClass) || ResourceClass->GetPathName() != Query.ResourceClassPath)) continue;
                if (Query.Purity >= 0 && PurityValue(Resource) != Query.Purity) continue;
                ++Scan->Counts[Index];
                break; // One physical actor must never satisfy two plan groups.
            }
            if (FPlatformTime::Seconds() >= Deadline) break;
        }
        if (*Scan->Iterator && Scan->Error.IsEmpty()) return true;
        BusyPlayers.Remove(Scan->Player);
        if (Scan->bCapture && Scan->Error.IsEmpty())
        {
            if (!StoreProject(Scan->ProjectPath, *Scan->Project)) Scan->Error = TEXT("Build project baseline could not be saved; automatic tracking remains inactive.");
            else CacheProject(Scan->ProjectPath, Scan->Project);
        }
        if (Scan->Error.IsEmpty()) Scan->Complete(Scan->Counts, FString());
        else Scan->Complete({}, Scan->Error);
        ScanHandles.Remove(*Handle);
        return false;
    }), 0.02f);
    ScanHandles.Add(*Handle);
}
void SFPBuildScan::Shutdown()
{
    for (auto Handle : ScanHandles) FTSTicker::GetCoreTicker().RemoveTicker(Handle);
    ScanHandles.Reset(); BusyPlayers.Reset(); ProjectCache.Reset();
}
