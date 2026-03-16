#pragma once
#include "Engine/Source/Runtime/Engine/Public/PrimitiveSceneProxy.h"
#include "Math/Vector.h"

class UStaticMeshComponent;
class FStaticMeshRenderData;

class FStaticMeshSceneProxy : public FPrimitiveSceneProxy
{
  public:
    FStaticMeshSceneProxy(UStaticMeshComponent *InComponent);
    FStaticMeshRenderData *RenderData;
    FVector               *Location;

  private:
};
