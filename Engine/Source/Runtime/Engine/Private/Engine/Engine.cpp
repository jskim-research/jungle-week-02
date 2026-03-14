#include "Engine/Engine.h"
#include "Class.h"
#include "Components/CubeComp.h"
#include "Components/PlaneComp.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComp.h"
#include "EditorViewportClient.h"
#include "Engine/PrimitiveType.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "SceneJson.h"
#include "SceneRawData.h"

namespace
{
    static void ApplyTransformToSceneComponent(USceneComponent    *InComponent,
                                               const ActorRawData &InRawData)
    {
        if (InComponent == nullptr)
        {
            return;
        }

        InComponent->RelativeLocation = InRawData.Location;
        InComponent->RelativeRotation = InRawData.Rotation;
        InComponent->RelativeScale3D = InRawData.Scale;
    }

    static USceneComponent *CreatePrimitiveComponent(EPrimitiveType InType)
    {
        switch (InType)
        {
        case EPrimitiveType::Cube:
        {
            UCubeComp *CubeComp = new UCubeComp();
            if (CubeComp != nullptr)
            {
                CubeComp->SetClass(UCubeComp::StaticClass());
                CubeComp->BoxExtent = FVector(50.0f, 50.0f, 50.0f);
            }
            return CubeComp;
        }

        case EPrimitiveType::Sphere:
        {
            USphereComp *SphereComp = new USphereComp();
            if (SphereComp != nullptr)
            {
                SphereComp->SetClass(USphereComp::StaticClass());
                SphereComp->Radius = 50.0f;
            }
            return SphereComp;
        }

        case EPrimitiveType::Plane:
        {
            UPlaneComp *PlaneComp = new UPlaneComp();
            if (PlaneComp != nullptr)
            {
                PlaneComp->SetClass(UPlaneComp::StaticClass());
            }
            return PlaneComp;
        }

        case EPrimitiveType::None:
        default:
        {
            USceneComponent *SceneComp = new USceneComponent();
            if (SceneComp != nullptr)
            {
                SceneComp->SetClass(USceneComponent::StaticClass());
            }
            return SceneComp;
        }
        }
    }

    static AActor *CreateActorFromRawData(const ActorRawData &InRawData)
    {
        AActor *NewActor = new AActor();
        if (NewActor == nullptr)
        {
            return nullptr;
        }

        NewActor->SetClass(AActor::StaticClass());
        NewActor->UUID = InRawData.UUID;

        const EPrimitiveType PrimitiveTypeValue = InRawData.Type;
        if (!PrimitiveType::IsValid(PrimitiveTypeValue))
        {
            delete NewActor;
            return nullptr;
        }

        USceneComponent *NewRootComponent = CreatePrimitiveComponent(PrimitiveTypeValue);
        if (NewRootComponent == nullptr)
        {
            delete NewActor;
            return nullptr;
        }

        ApplyTransformToSceneComponent(NewRootComponent, InRawData);
        NewActor->RootComponent = NewRootComponent;

        return NewActor;
    }

    static EPrimitiveType GetPrimitiveTypeFromComponentClass(const UClass *InClass)
    {
        if (InClass == nullptr)
        {
            return EPrimitiveType::None;
        }

        if (InClass->IsChildOf(UCubeComp::StaticClass()))
        {
            return EPrimitiveType::Cube;
        }

        if (InClass->IsChildOf(USphereComp::StaticClass()))
        {
            return EPrimitiveType::Sphere;
        }

        if (InClass->IsChildOf(UPlaneComp::StaticClass()))
        {
            return EPrimitiveType::Plane;
        }

        return EPrimitiveType::None;
    }

    static bool BuildRawDataFromActor(const AActor *InActor, ActorRawData &OutRawData)
    {
        if (InActor == nullptr)
        {
            return false;
        }

        const USceneComponent *RootComponent = InActor->RootComponent;
        if (RootComponent == nullptr)
        {
            return false;
        }

        const UClass *RootClass = RootComponent->GetClass();
        if (RootClass == nullptr)
        {
            return false;
        }

        const EPrimitiveType PrimitiveTypeValue = GetPrimitiveTypeFromComponentClass(RootClass);
        if (!PrimitiveType::IsValid(PrimitiveTypeValue))
        {
            return false;
        }

        OutRawData.UUID = InActor->UUID;
        OutRawData.Location = RootComponent->RelativeLocation;
        OutRawData.Rotation = RootComponent->RelativeRotation;
        OutRawData.Scale = RootComponent->RelativeScale3D;
        OutRawData.Type = PrimitiveTypeValue;

        return true;
    }
} // namespace

FEngine::FEngine() : World(), EditorViewportClient() {}

FEngine::~FEngine() = default;

bool FEngine::Init()
{
    EditorViewportClient.SetWorld(&World);
    return true;
}

void FEngine::Shutdown() { ClearWorld(); }

void FEngine::Tick(float DeltaTime) { EditorViewportClient.Tick(DeltaTime); }

void FEngine::Render() { EditorViewportClient.Draw(); }

bool FEngine::LoadSceneFromFile(const FString &FilePath)
{
    SceneRawData LoadedScene;
    if (!SceneJson::LoadScene(FilePath, LoadedScene))
    {
        return false;
    }

    return ApplySceneRawData(LoadedScene);
}

bool FEngine::ApplySceneRawData(const SceneRawData &InScene)
{
    TArray<AActor *> SpawnedActors;
    SpawnedActors.reserve(InScene.Actors.size());

    for (const ActorRawData &RawActor : InScene.Actors)
    {
        AActor *NewActor = CreateActorFromRawData(RawActor);
        if (NewActor == nullptr)
        {
            for (AActor *SpawnedActor : SpawnedActors)
            {
                delete SpawnedActor;
            }
            return false;
        }

        SpawnedActors.push_back(NewActor);
    }

    ClearWorld();
    World.AddActors(SpawnedActors);
    return true;
}

bool FEngine::BuildSceneRawData(SceneRawData &OutScene) const
{
    OutScene = SceneRawData{};
    OutScene.Version = 1;
    OutScene.NextUUID = 0;

    const TArray<AActor *> &Actors = World.GetActors();
    OutScene.Actors.reserve(Actors.size());

    uint32 MaxUUID = 0;

    for (const AActor *Actor : Actors)
    {
        ActorRawData RawData;
        if (!BuildRawDataFromActor(Actor, RawData))
        {
            return false;
        }

        if (RawData.UUID > MaxUUID)
        {
            MaxUUID = RawData.UUID;
        }

        OutScene.Actors.push_back(RawData);
    }

    OutScene.NextUUID = MaxUUID + 1;
    return true;
}

void FEngine::ClearWorld()
{
    // todo: Actor의 소유주 결정 후 구현
    // 액터 실체를 누가 가지는가? World 혹은 ObjectArray
    World.Clear();
}

UWorld &FEngine::GetWorld() { return World; }

const UWorld &FEngine::GetWorld() const { return World; }

FEditorViewportClient &FEngine::GetEditorViewportClient() { return EditorViewportClient; }

const FEditorViewportClient &FEngine::GetEditorViewportClient() const
{
    return EditorViewportClient;
}