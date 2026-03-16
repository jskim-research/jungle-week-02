#pragma once
#include "SceneComponent.h"

class FStaticMeshRenderData;
class FPrimitiveSceneProxy;

class UPrimitiveComponent : public USceneComponent
{
  public:
    static UClass *StaticClass();

  public:
    FStaticMeshRenderData *RenderData = nullptr;
    FPrimitiveSceneProxy  *CreateSceneProxy() const;
};