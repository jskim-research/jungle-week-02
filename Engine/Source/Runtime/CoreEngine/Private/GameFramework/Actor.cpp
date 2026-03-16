#include "GameFramework/Actor.h"
#include "Components/SceneComponent.h"

UClass *AActor::StaticClass()
{
    static UClass ActorClass("AActor", UObject::StaticClass(), sizeof(AActor));
    return &ActorClass;
}

FVector AActor::GetActorLocation() const
{
    return RootComponent ? RootComponent->GetRelativeLocation() : FVector{};
}

FRotator AActor::GetActorRotation() const
{
    return RootComponent ? RootComponent->GetRelativeRotation() : FRotator{};
}

FVector AActor::GetActorScale3D() const
{
    return RootComponent ? RootComponent->GetRelativeScale3D() : FVector(1.0f, 1.0f, 1.0f);
}

void AActor::SetActorLocation(const FVector &InLocation)
{
    if (RootComponent)
    {
        RootComponent->SetRelativeLocation(InLocation);
    }
}

void AActor::SetActorRotation(const FRotator &InRotation)
{
    if (RootComponent)
    {
        RootComponent->SetRelativeRotation(InRotation);
    }
}

void AActor::SetActorScale3D(const FVector &InScale)
{
    if (RootComponent)
    {
        RootComponent->SetRelativeScale3D(InScale);
    }
}