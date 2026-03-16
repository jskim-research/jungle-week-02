#pragma once
#include "Engine/Source/Runtime/Engine/Public/PrimitiveSceneProxy.h"
#include "Engine/Source/Runtime/Engine/Public/Components/CubeComp.h"
#include "Engine/Source/Runtime/Engine/Public/Components/SphereComp.h"
#include "Engine/Source/Runtime/Engine/Public/Components/PlaneComp.h"
#include "Math/Vector.h"

class UStaticMeshComponent;
class FStaticMeshRenderData;

class FStaticMeshSceneProxy : public FPrimitiveSceneProxy
{
  public:
    FStaticMeshSceneProxy(UStaticMeshComponent *InComponent);
    FStaticMeshSceneProxy(UCubeComp *InComponent);
    FStaticMeshSceneProxy(USphereComp *InComponent);
    FStaticMeshSceneProxy(UPlaneComp *InComponent);
    FStaticMeshRenderData *RenderData;
    const FVector         *Location;

  private:
};
