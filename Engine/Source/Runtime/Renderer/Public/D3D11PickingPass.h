#pragma once

#include "HAL/Platform.h"
#include "Math/Matrix.h"
#include <d3d11.h>

class FD3D11DynamicRHI;
class FScene;
class FSceneView;

struct FPickingConstants
{
    FMatrix MVP;
    uint32  ObjectId;
    float   Padding[3];
};

class FD3D11PickingPass
{
public:
    void Initialize(FD3D11DynamicRHI* InRHI);
    void Shutdown();

    void OnWindowResized(int32 InWidth, int32 InHeight);

    void RequestPick(FScene* InScene, const FSceneView* InSceneView, int32 MouseX, int32 MouseY);
    bool TryConsumePickResult(uint32& OutPickId);

private:
    void CreateResources(int32 Width, int32 Height);
    void ReleaseResources();

    void CreateShaders();
    void ReleaseShaders();

    void RenderPickingPass(FScene* InScene, const FSceneView* InSceneView);

private:
    FD3D11DynamicRHI* RHI = nullptr;

    ID3D11Texture2D* PickingTexture = nullptr;
    ID3D11RenderTargetView* PickingRTV = nullptr;
    ID3D11Texture2D* PickingDepthBuffer = nullptr;
    ID3D11DepthStencilView* PickingDSV = nullptr;

    ID3D11Texture2D* PickingReadbackPixel = nullptr;
    ID3D11Query* PickingFence = nullptr;

    ID3D11VertexShader* PickingVertexShader = nullptr;
    ID3D11PixelShader* PickingPixelShader = nullptr;
    ID3D11InputLayout* PickingInputLayout = nullptr;
    ID3D11Buffer* PickingConstantBuffer = nullptr;

    uint32 LastPickedId = 0;
    bool bPickRequestPending = false;
};