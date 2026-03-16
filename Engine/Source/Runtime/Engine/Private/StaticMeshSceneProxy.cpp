#include "Runtime/Engine/Public/StaticMeshSceneProxy.h"
#include "Runtime/Engine/Public/StaticMeshResources.h"
#include "Runtime/Engine/Public/Components/StaticMeshComponent.h"
#include "Runtime/Engine/Public/Engine/StaticMesh.h"

FStaticMeshSceneProxy::FStaticMeshSceneProxy(UStaticMeshComponent *InComponent)
    : FPrimitiveSceneProxy(InComponent)
{
    /** Prototype 패턴이라고 봐야하나? */
    RenderData = InComponent->GetStaticMesh()->RenderData;
    Location = &InComponent->GetRelativeLocation();
}