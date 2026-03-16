#include "GameFramework/Actor.h"
#include "Class.h"
#include "Object.h"
#include "Runtime/Engine/Public/Components/SceneComponent.h"
#include "Runtime/Engine/Public/Components/StaticMeshComponent.h"
#include "Runtime/Engine/Public/Components/PlaneComp.h"
#include "Runtime/Engine/Public/Components/CubeComp.h"
#include "Runtime/Engine/Public/Components/SphereComp.h"
#include "Runtime/Engine/Public/StaticMeshResources.h"
#include "Runtime/Engine/Public/Engine/StaticMesh.h"
#include "Runtime/Engine/Public/EngineGlobals.h"

UClass *AActor::StaticClass()
{
    static UClass ActorClass("AActor", UObject::StaticClass(), sizeof(AActor));
    return &ActorClass;
}

UWorld* AActor::GetWorld() const { return World; }

void AActor::PostActorCreated() 
{
    // Default Root Component
    RootComponent = new USceneComponent; 
    RootComponent->SetOwner(this);
}

USceneComponent *AActor::GetRootComponent() const { return RootComponent; }

void AActor::SetRootComponent(USceneComponent *InComponent) 
{ 
    if (InComponent)
    {
        if (RootComponent)
        {
            InComponent->SetOwner(RootComponent->GetOwner());
            InComponent->RelativeLocation = RootComponent->RelativeLocation;
            InComponent->RelativeRotation = RootComponent->RelativeRotation;
            InComponent->RelativeScale3D = RootComponent->RelativeScale3D;
            
            RootComponent->DestroyComponent();
            delete RootComponent;
            RootComponent = nullptr;

            RootComponent = InComponent;
        }
        else
        {
            RootComponent = InComponent;
        }

        RootComponent->RegisterComponent();
    }
    else
    {
        if (RootComponent)
        {
            // InComponent == nullptr 인 경우 RootComponent 해제

            RootComponent->DestroyComponent();
            delete RootComponent;
            RootComponent = nullptr; 
        }
        else
        {
            // do nothing
        }

    }
}
