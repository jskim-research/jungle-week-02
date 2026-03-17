#pragma once

#include "HAL/Platform.h"
#include "Math/Matrix.h"
#include "Math/Vector4.h"
#include <d3d11.h>

class FD3D11DynamicRHI;
struct FStaticMeshBuildVertex;

struct alignas(16) FConstants
{
    FMatrix  MVP;
    FVector4 ConstantColor;
    int      UseConstantColor;
};

class FD3D11SimpleMeshPassRenderer
{
  public:
    void Initialize(FD3D11DynamicRHI *InRHI);
    void Shutdown();

    void PrepareShader();
    void RenderPrimitive(ID3D11Buffer *VertexBuffer, UINT NumVertices);

    void UpdateConstant(const FMatrix &World, const FMatrix &View, const FMatrix &Projection,
                        const FVector4 &Color, bool UseConstantColor = false);

    ID3D11Buffer *CreateVertexBuffer(FStaticMeshBuildVertex *Vertices, UINT ByteWidth);
    void          ReleaseVertexBuffer(ID3D11Buffer *VertexBuffer);

  private:
    void CreateShader();
    void CreateConstantBuffer();
    void ReleaseShader();
    void ReleaseConstantBuffer();

  private:
    ID3D11Device        *GetDevice() const;
    ID3D11DeviceContext *GetDeviceContext() const;

    static void ReleaseBlob(ID3DBlob *&Blob);

    bool CompileShaderFromFile(const wchar_t *FileName, const char *EntryPoint, const char *Target,
                               ID3DBlob *&OutShaderBlob);

    bool CreateVertexShaderInternal(ID3DBlob *VertexShaderBlob);
    bool CreatePixelShaderInternal(ID3DBlob *PixelShaderBlob);
    bool CreateInputLayoutInternal(ID3DBlob *VertexShaderBlob);

  private:
    FD3D11DynamicRHI *RHI = nullptr;

    ID3D11InputLayout  *SimpleInputLayout = nullptr;
    ID3D11VertexShader *SimpleVertexShader = nullptr;
    ID3D11PixelShader  *SimplePixelShader = nullptr;
    ID3D11Buffer       *ConstantBuffer = nullptr;

    UINT Stride = 0;
};