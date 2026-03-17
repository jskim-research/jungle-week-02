#pragma once

#include "Components.h"
#include "Containers/Array.h"
#include <d3d11.h>

class FStaticMeshRenderData
{
  public:
    bool IsValid() const { return Vertices.size() > 0; }

    void SetVertexBuffer(ID3D11Buffer *InVertexBuffer) { VertexBuffer = InVertexBuffer; }

  public:
    TArray<FStaticMeshBuildVertex> Vertices;
    ID3D11Buffer                  *VertexBuffer = nullptr;

    // Instance 는 증가 가능하므로 MaxCount 관리
    ID3D11Buffer                  *InstanceBuffer = nullptr;
    uint32        CurrentMaxInstanceCount = 1024;
};
