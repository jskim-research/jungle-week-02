#pragma once
#include "Components/CubeComp.h"
#include "Components/PlaneComp.h"
#include "Components/SphereComp.h"
#include "Math/Vector.h"
#include "PrimitiveSceneProxy.h"

class UStaticMeshComponent;
class FStaticMeshRenderData;

class FStaticMeshSceneProxy : public FPrimitiveSceneProxy
{
  public:
    FStaticMeshSceneProxy(UStaticMeshComponent *InComponent);
    FStaticMeshSceneProxy(UCubeComp *InComponent);
    FStaticMeshSceneProxy(USphereComp *InComponent);
    FStaticMeshSceneProxy(UPlaneComp *InComponent);

    FStaticMeshRenderData *RenderData = nullptr;
    const FVector         *Location = nullptr;
    uint32                 PickId = 0;

  private:
};