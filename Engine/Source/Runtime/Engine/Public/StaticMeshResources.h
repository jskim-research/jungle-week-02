#pragma once
#include "Runtime/Engine/Public/Components.h"
#include "Runtime/Core/Public/HAL/Platform.h"
#include "Containers/Array.h"
#include "Math/Vector.h"
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler")
#include <d3d11.h>
#include <d3dcompiler.h>

class FStaticMeshRenderData
{
  public:
    bool IsValid() const { return Vertices.size() > 0; }

    void SetVertexBuffer(ID3D11Buffer *InVertexBuffer) { VertexBuffer = InVertexBuffer; }

    /** 현재는 vertices 저장 안함. VertexBuffer 로 바로 들고 있음 */
    TArray<FStaticMeshBuildVertex> Vertices;
    SIZE_T                         VertexNum;

    /** RHI 계층으로 추후 변경 예정 **/
    ID3D11Buffer                  *VertexBuffer;
};
