#include "Components/CubeComp.h"
#include "Class.h"
#include "Runtime/Engine/Public/Engine/World.h"
#include "Runtime/Engine/Public/GameFramework/Actor.h"
#include "Runtime/Engine/Public/StaticMeshSceneProxy.h"

UCubeComp::UCubeComp() { SetClass(UCubeComp::StaticClass()); }

UClass *UCubeComp::StaticClass()
{
    static UClass StaticCls("UCubeComp", UPrimitiveComponent::StaticClass(), sizeof(UCubeComp));
    return &StaticCls;
}

void UCubeComp::OnRegister()
{
    AActor *Owner = GetOwner();
    UWorld *World = Owner->GetWorld();

    if (World)
    {
        FScene *Scene = World->GetScene();
        Scene->AddPrimitive(new FStaticMeshSceneProxy(this));
    }
}
