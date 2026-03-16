#include "Components/PlaneComp.h"
#include "Class.h"
#include "Runtime/Engine/Public/Engine/World.h"
#include "Runtime/Engine/Public/GameFramework/Actor.h"
#include "Runtime/Engine/Public/StaticMeshSceneProxy.h"

 UPlaneComp::UPlaneComp() 
 { 
     SetClass(UPlaneComp::StaticClass());
 }

UClass *UPlaneComp::StaticClass()
{
    static UClass StaticCls("UPlaneComp", UPrimitiveComponent::StaticClass(), sizeof(UPlaneComp));
    return &StaticCls;
}

void UPlaneComp::OnRegister()
{
    AActor *Owner = GetOwner();
    UWorld *World = Owner->GetWorld();

    if (World)
    {
        FScene *Scene = World->GetScene();
        Scene->AddPrimitive(new FStaticMeshSceneProxy(this));
    }
}
