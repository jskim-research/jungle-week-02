#pragma once
#include "Engine/Source/Runtime/Engine/Public/PrimitiveSceneProxy.h"
#include "Engine/Source/Runtime/Engine/Public/StaticMeshResources.h"

class FStaticMeshSceneProxy : public FPrimitiveSceneProxy
{
  public:
    FStaticMeshRenderData *RenderData;

  private:
};
