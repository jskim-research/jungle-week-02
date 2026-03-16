#pragma once
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler")

#include <d3d11.h>
#include <d3dcompiler.h>
#include "Runtime/Core/Public/Math/Vector.h"
#include "Runtime/Core/Public/Math/Vector4.h"
#include "Runtime/Core/Public/Math/Matrix.h"
#include "Runtime/Core/Public/Math/Ray.h"
#include "Runtime/Engine/Public/Components.h"
#include "Runtime/Renderer/Public/Scene.h"

class FScene;

struct FColor
{
    float R, G, B, A;
    FColor(float InR = 0, float InG = 0, float InB = 0, float InA = 0)
        : R(InR), G(InG), B(InB), A(InA)
    {
    }
};

struct FConstants
{
    FMatrix  MVP;
    FVector4 Color;
};

struct FPickingConstants
{
    FMatrix MVP;
    uint32  ObjectId;
    float   Padding[3];
};

class FRendererModule
{
public:
    /** 시작 시 Application Handle 을 받아 초기화 */
    void StartupModule(HWND hWnd);

    /** 종료 시 해제 */
    void ShutdownModule();

    /** Scene Rendering 준비 */
    void BeginRendering();

public:
    void Create(HWND hWindow);

    void CreateDeviceAndSwapChain(HWND hWindow);

    void CreateFrameBuffer();

    void CreateDepthStencilBuffer();

    void CreateDepthStencilState();

    void ReleaseDepthStencilBuffer();

    void ReleaseDepthStencilState();

    void CreateRasterizerState();

    void SwapBuffer();

    void CreateShader();

    ID3D11Buffer *CreateVertexBuffer(FStaticMeshBuildVertex *vertices, UINT byteWidth);

    void CreateConstantBuffer();

    void Prepare();

    void PrepareShader();

    void RenderPrimitive(ID3D11Buffer *pBuffer, UINT numVertices);

    void UpdateConstant(const FMatrix &mvp, const FVector4 Color);

    void Release();

    void ReleaseDeviceAndSwapChain();

    void ReleaseShader();

    void ReleaseRasterizerState();

    void ReleaseFrameBuffer();

    void ReleaseVertexBuffer(ID3D11Buffer *vertexBuffer) { vertexBuffer->Release(); }

    void ReleaseConstantBuffer();
    bool IntersectRayAABB(
    const FRay& Ray,
    const FVector& BoxMin,
    const FVector& BoxMax,
    float& OutT);

bool IntersectRayTriangle(
    const FRay& Ray,
    const FVector& V0,
    const FVector& V1,
    const FVector& V2,
    float& OutT);
    void OnWindowResized(int32 InWidth, int32 InHeight);

    FScene *GetScene() const { return Scene; }

    /** Picking Functions */
    void CreatePickingResources();
    void ReleasePickingResources();
    uint32 ReadPickingId(int32 MouseX, int32 MouseY);
    void RenderPickingPass();

private:
    // Graphics Infrastructure
    ID3D11Device        *Device = nullptr;
    ID3D11DeviceContext *DeviceContext = nullptr;
    IDXGISwapChain      *SwapChain = nullptr;

    // IA
    ID3D11InputLayout *SimpleInputLayout;
    unsigned int       Stride;

    // VS
    ID3D11VertexShader *SimpleVertexShader;

    // RS
    ID3D11RasterizerState *RasterizerState = nullptr;
    D3D11_VIEWPORT         ViewportInfo;

    // PS
    ID3D11PixelShader *SimplePixelShader;

    // OM
    ID3D11Texture2D        *FrameBuffer = nullptr;
    ID3D11RenderTargetView *FrameBufferRTV = nullptr;
    FLOAT                   ClearColor[4] = {0.025f, 0.025f, 0.025f, 1.0f};
    ID3D11Texture2D         *DepthStencilBuffer = nullptr;
    ID3D11DepthStencilView  *DepthStencilView = nullptr;
    ID3D11DepthStencilState *DepthStencilState = nullptr;

    ID3D11Buffer *ConstantBuffer = nullptr;

    /** Picking Resources */
    ID3D11Texture2D        *PickingTexture = nullptr;
    ID3D11RenderTargetView *PickingRTV = nullptr;
    ID3D11Texture2D        *PickingDepthBuffer = nullptr;
    ID3D11DepthStencilView *PickingDSV = nullptr;
    //ID3D11Texture2D        *PickingReadbackTexture = nullptr;

    ID3D11VertexShader     *PickingVertexShader = nullptr;
    ID3D11PixelShader      *PickingPixelShader = nullptr;
    ID3D11Buffer           *PickingConstantBuffer = nullptr;
    ID3D11Texture2D        *PickingReadbackPixel = nullptr; // 1x1 staging texture
    uint32                  LastPickedId = 0;

    public:
    void RequestPick(int32 MouseX, int32 MouseY);
    bool TryConsumePickResult(uint32 &OutPickId);

  private:
    ID3D11Query *PickingFence = nullptr;
    bool         bPickRequestPending = false;

    LARGE_INTEGER StartTime, EndTime, Frequency;
    SIZE_T        TestVertexNum = 0;

    FScene *Scene;
};