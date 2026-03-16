#include "GameFramework/Actor.h"
#include "Class.h"
#include "Object.h"
#include "Runtime/Engine/Public/Components/SceneComponent.h"
#include "Runtime/Engine/Public/Components/StaticMeshComponent.h"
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
    /** 현재는 Child 없이 RootComponent 만 있다고 가정 */
    UStaticMeshComponent *StaticMeshComp = new UStaticMeshComponent;

    StaticMeshComp->StaticMesh = GTestCube;
    StaticMeshComp->SetOwner(this);

    RootComponent = StaticMeshComp;
    RootComponent->RegisterComponent();
}
