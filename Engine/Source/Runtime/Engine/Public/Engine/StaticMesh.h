#pragma once

#include "Containers/Array.h"
#include "Math/Vector.h"
#include "Object.h"
#include "Engine/Source/Runtime/Engine/Public/StaticMeshResources.h"

class UStaticMesh : public UObject
{
  public:
    FStaticMeshRenderData *RenderData;

    void Initialize()
    {
        RenderData = new FStaticMeshRenderData();
    }

  public:
    bool IsValid() const { return RenderData && RenderData->IsValid(); }
};