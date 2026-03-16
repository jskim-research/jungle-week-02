#include "Components/PrimitiveComponent.h"
#include "Class.h"
#include "Runtime/Engine/Public/Engine/World.h"
#include "Runtime/Engine/Public/GameFramework/Actor.h"
#include "Runtime/Renderer/Public/Scene.h"

UClass *UPrimitiveComponent::StaticClass()
{
    static UClass StaticCls("UPrimitiveComponent", USceneComponent::StaticClass(), sizeof(UPrimitiveComponent));
    return &StaticCls;
}

void UPrimitiveComponent::OnRegister()
{
    AActor *Owner = GetOwner();
    UWorld *World = Owner->GetWorld();

    if (World)
    {
        FScene *Scene = World->GetScene();
        Scene->AddPrimitive(new FPrimitiveSceneProxy(this));
    }
}
