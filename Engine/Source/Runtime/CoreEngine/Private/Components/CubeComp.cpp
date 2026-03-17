#include "Components/CubeComp.h"
#include "Class.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "StaticMeshSceneProxy.h"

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
        PickId = World->RegisterComponent(this);
        FScene *Scene = World->GetScene();
        Scene->AddPrimitive(static_cast<FPrimitiveSceneProxy *>(new FStaticMeshSceneProxy(this)));
    }
}
