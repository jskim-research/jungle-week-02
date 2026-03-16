#include "Runtime/Engine/Public/Components/StaticMeshComponent.h"
#include "Runtime/Engine/Public/Engine/World.h"
#include "Runtime/Engine/Public/GameFramework/Actor.h"
#include "Runtime/Engine/Public/StaticMeshSceneProxy.h"

void UStaticMeshComponent::OnRegister()
{
    AActor *Owner = GetOwner();
    UWorld *World = Owner->GetWorld();

    if (World)
    {
        PickId = World->RegisterComponent(this);
        FScene *Scene = World->GetScene();
        Scene->AddPrimitive(new FStaticMeshSceneProxy(this));
    }
}
