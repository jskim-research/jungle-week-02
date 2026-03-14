#pragma once

#include "Containers/Array.h"
#include "Math/FVector.h"
#include "UObject.h"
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