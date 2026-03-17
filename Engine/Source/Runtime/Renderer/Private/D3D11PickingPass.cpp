#include "D3D11PickingPass.h"
#include "D3D11DynamicRHI.h"
#include "Scene.h"
#include "SceneView.h"
#include "StaticMeshResources.h"
#include "StaticMeshSceneProxy.h"
#include <d3dcompiler.h>

void FD3D11PickingPass::Initialize(FD3D11DynamicRHI* InRHI)
{
    RHI = InRHI;
    CreateShaders();
    
    const D3D11_VIEWPORT& Viewport = RHI->GetCameraport();
    CreateResources((int32)Viewport.Width, (int32)Viewport.Height);
}

void FD3D11PickingPass::Shutdown()
{
    ReleaseResources();
    ReleaseShaders();
    RHI = nullptr;
}

void FD3D11PickingPass::OnWindowResized(int32 InWidth, int32 InHeight)
{
    ReleaseResources();
    CreateResources(InWidth, InHeight);
}

void FD3D11PickingPass::RequestPick(FScene* InScene, const FSceneView* InSceneView, int32 MouseX, int32 MouseY)
{
    if (!PickingTexture || !PickingReadbackPixel || !PickingFence || !RHI)
        return;

    ID3D11DeviceContext* DeviceContext = RHI->GetDeviceContext();
    const D3D11_VIEWPORT& Viewport = RHI->GetCameraport();

    if (MouseX < 0 || MouseX >= (int32)Viewport.Width || MouseY < 0 || MouseY >= (int32)Viewport.Height)
    {
        LastPickedId = 0;
        bPickRequestPending = false;
        return;
    }

    RenderPickingPass(InScene, InSceneView);

    D3D11_BOX srcBox = {};
    srcBox.left = (UINT)MouseX;
    srcBox.right = (UINT)MouseX + 1;
    srcBox.top = (UINT)MouseY;
    srcBox.bottom = (UINT)MouseY + 1;
    srcBox.front = 0;
    srcBox.back = 1;

    DeviceContext->CopySubresourceRegion(PickingReadbackPixel, 0, 0, 0, 0, PickingTexture, 0, &srcBox);
    DeviceContext->End(PickingFence);

    bPickRequestPending = true;
}

bool FD3D11PickingPass::TryConsumePickResult(uint32& OutPickId)
{
    if (!bPickRequestPending || !PickingFence || !PickingReadbackPixel || !RHI)
        return false;

    ID3D11DeviceContext* DeviceContext = RHI->GetDeviceContext();

    const HRESULT fenceHr = DeviceContext->GetData(PickingFence, nullptr, 0, D3D11_ASYNC_GETDATA_DONOTFLUSH);
    if (fenceHr != S_OK)
        return false;

    D3D11_MAPPED_SUBRESOURCE ms = {};
    const HRESULT mapHr = DeviceContext->Map(PickingReadbackPixel, 0, D3D11_MAP_READ, D3D11_MAP_FLAG_DO_NOT_WAIT, &ms);
    if (FAILED(mapHr))
        return false;

    LastPickedId = *(const uint32*)ms.pData;
    DeviceContext->Unmap(PickingReadbackPixel, 0);

    bPickRequestPending = false;
    OutPickId = LastPickedId;
    return true;
}

void FD3D11PickingPass::CreateResources(int32 Width, int32 Height)
{
    if (Width <= 0 || Height <= 0) return;

    ID3D11Device* Device = RHI->GetDevice();

    // Picking Texture
    D3D11_TEXTURE2D_DESC texDesc = {};
    texDesc.Width = (UINT)Width;
    texDesc.Height = (UINT)Height;
    texDesc.MipLevels = 1;
    texDesc.ArraySize = 1;
    texDesc.Format = DXGI_FORMAT_R32_UINT;
    texDesc.SampleDesc.Count = 1;
    texDesc.Usage = D3D11_USAGE_DEFAULT;
    texDesc.BindFlags = D3D11_BIND_RENDER_TARGET;
    Device->CreateTexture2D(&texDesc, nullptr, &PickingTexture);
    Device->CreateRenderTargetView(PickingTexture, nullptr, &PickingRTV);

    // Picking Depth
    D3D11_TEXTURE2D_DESC depthDesc = texDesc;
    depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    Device->CreateTexture2D(&depthDesc, nullptr, &PickingDepthBuffer);
    Device->CreateDepthStencilView(PickingDepthBuffer, nullptr, &PickingDSV);

    // Readback Pixel
    D3D11_TEXTURE2D_DESC rbDesc = {};
    rbDesc.Width = 1;
    rbDesc.Height = 1;
    rbDesc.MipLevels = 1;
    rbDesc.ArraySize = 1;
    rbDesc.Format = DXGI_FORMAT_R32_UINT;
    rbDesc.SampleDesc.Count = 1;
    rbDesc.Usage = D3D11_USAGE_STAGING;
    rbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    Device->CreateTexture2D(&rbDesc, nullptr, &PickingReadbackPixel);

    // Fence
    D3D11_QUERY_DESC qDesc = {};
    qDesc.Query = D3D11_QUERY_EVENT;
    Device->CreateQuery(&qDesc, &PickingFence);

    // Constant Buffer
    D3D11_BUFFER_DESC cbDesc = {};
    cbDesc.ByteWidth = sizeof(FPickingConstants);
    cbDesc.Usage = D3D11_USAGE_DEFAULT;
    cbDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    Device->CreateBuffer(&cbDesc, nullptr, &PickingConstantBuffer);
}

void FD3D11PickingPass::ReleaseResources()
{
    if (PickingTexture) PickingTexture->Release(); PickingTexture = nullptr;
    if (PickingRTV) PickingRTV->Release(); PickingRTV = nullptr;
    if (PickingDepthBuffer) PickingDepthBuffer->Release(); PickingDepthBuffer = nullptr;
    if (PickingDSV) PickingDSV->Release(); PickingDSV = nullptr;
    if (PickingReadbackPixel) PickingReadbackPixel->Release(); PickingReadbackPixel = nullptr;
    if (PickingFence) PickingFence->Release(); PickingFence = nullptr;
    if (PickingConstantBuffer) PickingConstantBuffer->Release(); PickingConstantBuffer = nullptr;
}

void FD3D11PickingPass::CreateShaders()
{
    ID3D11Device* Device = RHI->GetDevice();
    ID3DBlob* vsBlob = nullptr;
    ID3DBlob* psBlob = nullptr;
    ID3DBlob* errorBlob = nullptr;

    D3DCompileFromFile(L"Engine/Shaders/Shader.hlsl", nullptr, nullptr, "pickingVS", "vs_5_0", 0, 0, &vsBlob, &errorBlob);
    Device->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &PickingVertexShader);

    D3D11_INPUT_ELEMENT_DESC layout[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
    };
    Device->CreateInputLayout(layout, ARRAYSIZE(layout), vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), &PickingInputLayout);

    D3DCompileFromFile(L"Engine/Shaders/Shader.hlsl", nullptr, nullptr, "pickingPS", "ps_5_0", 0, 0, &psBlob, &errorBlob);
    Device->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &PickingPixelShader);

    if (vsBlob) vsBlob->Release();
    if (psBlob) psBlob->Release();
    if (errorBlob) errorBlob->Release();
}

void FD3D11PickingPass::ReleaseShaders()
{
    if (PickingVertexShader) PickingVertexShader->Release(); PickingVertexShader = nullptr;
    if (PickingPixelShader) PickingPixelShader->Release(); PickingPixelShader = nullptr;
    if (PickingInputLayout) PickingInputLayout->Release(); PickingInputLayout = nullptr;
}

void FD3D11PickingPass::RenderPickingPass(FScene* InScene, const FSceneView* InSceneView)
{
    if (!InScene || !InSceneView || !RHI) return;

    ID3D11DeviceContext* DeviceContext = RHI->GetDeviceContext();

    DeviceContext->OMSetRenderTargets(1, &PickingRTV, PickingDSV);
    UINT clearId[4] = { 0, 0, 0, 0 };
    DeviceContext->ClearRenderTargetView(PickingRTV, (const float*)clearId);
    DeviceContext->ClearDepthStencilView(PickingDSV, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);

    DeviceContext->IASetInputLayout(PickingInputLayout);
    DeviceContext->VSSetShader(PickingVertexShader, nullptr, 0);
    DeviceContext->PSSetShader(PickingPixelShader, nullptr, 0);
    DeviceContext->VSSetConstantBuffers(1, 1, &PickingConstantBuffer);
    DeviceContext->PSSetConstantBuffers(1, 1, &PickingConstantBuffer);

    const FMatrix V = InSceneView->GetCameraMatrix();
    const FMatrix P = InSceneView->GetProjectionMatrix();

    UINT Stride = sizeof(FStaticMeshBuildVertex);
    UINT Offset = 0;

    for (FPrimitiveSceneProxy* Proxy : InScene->Primitives)
    {
        FStaticMeshSceneProxy* MeshProxy = dynamic_cast<FStaticMeshSceneProxy*>(Proxy);
        if (MeshProxy == nullptr ||
            MeshProxy->RenderData == nullptr ||
            MeshProxy->RenderData->VertexBuffer == nullptr ||
            MeshProxy->RenderData->Vertices.empty())
        {
            continue;
        }

        FPickingConstants Constants = {};
        Constants.MVP = MeshProxy->GetModelMatrix().GetTranspose() * V.GetTranspose() * P.GetTranspose();
        Constants.ObjectId = MeshProxy->PickId;
        DeviceContext->UpdateSubresource(PickingConstantBuffer, 0, nullptr, &Constants, 0, 0);

        DeviceContext->IASetVertexBuffers(0, 1, &MeshProxy->RenderData->VertexBuffer, &Stride, &Offset);
        DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        DeviceContext->Draw(static_cast<UINT>(MeshProxy->RenderData->Vertices.size()), 0);
    }

    ID3D11RenderTargetView* nullRTV = nullptr;
    DeviceContext->OMSetRenderTargets(1, &nullRTV, nullptr);
}