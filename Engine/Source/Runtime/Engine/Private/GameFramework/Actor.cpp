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

FVector AActor::GetActorLocation() 
{
    return (RootComponent != nullptr) ? RootComponent->GetRelativeLocation() : FVector::Zero;
}

FRotator AActor::GetActorRotation() 
{
    return (RootComponent != nullptr) ? RootComponent->GetRelativeRotation() : FRotator::Zero;
}

FVector AActor::GetActorScale3D() 
{  
    return (RootComponent != nullptr) ? RootComponent->GetRelativeScale3D() : FVector::Zero;
}

void AActor::SetActorLocation(FVector InRelativeLocation) 
{
    if (RootComponent)
    {
        RootComponent->SetRelativeLocation(InRelativeLocation);
    }
}

void AActor::SetActorRotation(FRotator InRelativeRotation) 
{
    if (RootComponent)
    {
        if (InRelativeRotation.Pitch >= -89.f && InRelativeRotation.Pitch <= 89.f)
        {
            RootComponent->SetRelativeRotation(InRelativeRotation);
        }
    }
}

void AActor::SetActorScale3D(FVector InScale3D) 
{
    if (RootComponent)
    {
        RootComponent->SetRelativeScale3D(InScale3D);
    }
}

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
            InComponent->SetRelativeLocation(RootComponent->GetRelativeLocation());
            InComponent->SetRelativeRotation(RootComponent->GetRelativeRotation());
            InComponent->SetRelativeScale3D(RootComponent->GetRelativeScale3D());
            
            RootComponent->DestroyComponent();
            delete RootComponent;
            RootComponent = nullptr;

            RootComponent = InComponent;
        }
        else
        {
            InComponent->SetOwner(this);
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
