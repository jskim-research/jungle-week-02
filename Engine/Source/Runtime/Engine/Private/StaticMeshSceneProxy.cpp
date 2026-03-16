#include "Runtime/Engine/Public/StaticMeshSceneProxy.h"
#include "Runtime/Engine/Public/StaticMeshResources.h"
#include "Runtime/Engine/Public/Components/StaticMeshComponent.h"
#include "Runtime/Engine/Public/Engine/StaticMesh.h"
#include "Runtime/Engine/Public/EngineGlobals.h"

FStaticMeshSceneProxy::FStaticMeshSceneProxy(UStaticMeshComponent *InComponent)
    : FPrimitiveSceneProxy(InComponent)
{
    /** Prototype 패턴이라고 봐야하나? */
    RenderData = InComponent->GetStaticMesh()->RenderData;
    Location = &InComponent->GetRelativeLocation();
}

FStaticMeshSceneProxy::FStaticMeshSceneProxy(UCubeComp *InComponent)
    : FPrimitiveSceneProxy(InComponent)
{
    RenderData = GTestCube->RenderData;
    Location = &InComponent->GetRelativeLocation();
}

FStaticMeshSceneProxy::FStaticMeshSceneProxy(USphereComp *InComponent)
    : FPrimitiveSceneProxy(InComponent)
{
    RenderData = GTestSphere->RenderData;
    Location = &InComponent->GetRelativeLocation();
}

FStaticMeshSceneProxy::FStaticMeshSceneProxy(UPlaneComp *InComponent)
    : FPrimitiveSceneProxy(InComponent)
{
    RenderData = GTestPlane->RenderData;
    Location = &InComponent->GetRelativeLocation();
}
