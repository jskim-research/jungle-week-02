#include "PrimitiveSceneProxy.h"

class FStaticMeshRenderData;

class FStaticMeshSceneProxy : public FPrimitiveSceneProxy
{
  public:
    FStaticMeshRenderData *RenderData = nullptr;
};