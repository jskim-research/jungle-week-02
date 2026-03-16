#include "Class.h"
#include "Components/SphereComp.h"
#include "Runtime/Engine/Public/Engine/World.h"
#include "Runtime/Engine/Public/GameFramework/Actor.h"
#include "Runtime/Engine/Public/StaticMeshSceneProxy.h"

 USphereComp::USphereComp() { SetClass(USphereComp::StaticClass()); }

UClass *USphereComp::StaticClass()
{
    static UClass StaticCls("USphereComp", UPrimitiveComponent::StaticClass(), sizeof(USphereComp));
    return &StaticCls;
}

void USphereComp::OnRegister()
{
    AActor *Owner = GetOwner();
    UWorld *World = Owner->GetWorld();

    if (World)
    {
        FScene *Scene = World->GetScene();
        Scene->AddPrimitive(new FStaticMeshSceneProxy(this));
    }
}
