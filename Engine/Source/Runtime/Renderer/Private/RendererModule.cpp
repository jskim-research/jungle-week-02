#pragma once
#include "Engine/Source/Runtime/Renderer/Public/RendererModule.h"
#include "Engine/Source/Editor/public/EditorViewport.h"
#include "Engine/Source/Runtime/Core/CoreGlobals.h"
#include "Engine/Source/Runtime/Engine/Public/StaticMeshSceneProxy.h"
#include "Engine/Source/ThirdParty/imgui/imgui_impl_win32.h"
#include "Scene.h"
#include "UIManager.h"
#include "imgui.h"
#include <Windows.h>
// Test
#include "Runtime/Engine/Public/EngineGlobals.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam,
                                                             LPARAM lParam);

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
        return true;

    switch (message)
    {
    case WM_DESTROY:
        // Signal that the app should quit
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }

    return 0;
}

void FRendererModule::StartupModule(HWND hWnd)
{
    Create(hWnd);
    CreateShader();
    CreateConstantBuffer();
    SUIManager::Get().Initialize(hWnd, Device, DeviceContext);
    QueryPerformanceFrequency(&Frequency);

    Scene = new FScene;
}

void FRendererModule::ShutdownModule()
{
    SUIManager::Get().Shutdown();
    ReleaseConstantBuffer();
    ReleaseShader();
    Release();
}

void FRendererModule::BeginRendering()
{
    MSG msg;
    // 테스트
    static LARGE_INTEGER PrevTime;
    static bool          bTimeInit = false;
    if (!bTimeInit)
    {
        QueryPerformanceCounter(&PrevTime);
        bTimeInit = true;
    }
    LARGE_INTEGER CurrentTime;
    QueryPerformanceCounter(&CurrentTime);

    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
        if (msg.message == WM_QUIT)
        {
            GIsRequestingExit = true;
            break;
        }
    }

    /*
        Rendering
    */
    Prepare();
    PrepareShader();

    /* TEST : CUBE */

    FMatrix m = FMatrix::Identity;
    m.M[0][0] = 10.0f;
    m.M[1][1] = 10.0f;
    m.M[2][2] = 10.0f;

    FMatrix  v = FMatrix::Identity;
    FMatrix  p = FMatrix::Identity;
    FVector4 Color(1.0f, 1.0f, 1.0f, 1.0f);

    if (GSceneView)
    {
        v = GSceneView->GetViewMatrix();
        p = GSceneView->GetProjectionMatrix();

        for (FPrimitiveSceneProxy *PrimitiveSceneProxy : Scene->Primitives)
        {
            FStaticMeshSceneProxy *StaticMeshSceneProxy =
                static_cast<FStaticMeshSceneProxy *>(PrimitiveSceneProxy);

            m.M[3][0] = StaticMeshSceneProxy->Location->X;
            m.M[3][1] = StaticMeshSceneProxy->Location->Y;
            m.M[3][2] = StaticMeshSceneProxy->Location->Z;

            FMatrix MVP = m * v * p;
            UpdateConstant(MVP, Color);
            RenderPrimitive(StaticMeshSceneProxy->RenderData->VertexBuffer,
                            StaticMeshSceneProxy->RenderData->VertexNum);
        }
    }

    SUIManager::Get().BeginFrame();
    SUIManager::Get().RenderAll();
    SUIManager::Get().EndFrame();

    SwapBuffer();
}

void FRendererModule::Create(HWND hWindow)
{
    CreateDeviceAndSwapChain(hWindow);

    CreateFrameBuffer();

    CreateDepthStencilBuffer();

    CreateRasterizerState();

    CreateDepthStencilState();

    CreatePickingResources();

    D3D11_QUERY_DESC qd = {};
    qd.Query = D3D11_QUERY_EVENT;
    Device->CreateQuery(&qd, &PickingFence);
}

void FRendererModule::CreateDeviceAndSwapChain(HWND hWindow)
{
    D3D_FEATURE_LEVEL featurelevels[] = {D3D_FEATURE_LEVEL_11_0};

    DXGI_SWAP_CHAIN_DESC swapchaindesc = {};
    swapchaindesc.BufferDesc.Width = 0;
    swapchaindesc.BufferDesc.Height = 0;
    swapchaindesc.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    swapchaindesc.SampleDesc.Count = 1;
    swapchaindesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapchaindesc.BufferCount = 2;
    swapchaindesc.OutputWindow = hWindow;
    swapchaindesc.Windowed = TRUE;
    swapchaindesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

    D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                  D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_DEBUG,
                                  featurelevels, ARRAYSIZE(featurelevels), D3D11_SDK_VERSION,
                                  &swapchaindesc, &SwapChain, &Device, nullptr, &DeviceContext);

    SwapChain->GetDesc(&swapchaindesc);

    ViewportInfo = {
        0.0f, 0.0f, (float)swapchaindesc.BufferDesc.Width, (float)swapchaindesc.BufferDesc.Height,
        0.0f, 1.0f};
}

void FRendererModule::CreateFrameBuffer()
{
    SwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void **)&FrameBuffer);

    D3D11_RENDER_TARGET_VIEW_DESC framebufferRTVdesc = {};
    framebufferRTVdesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
    framebufferRTVdesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;

    Device->CreateRenderTargetView(FrameBuffer, &framebufferRTVdesc, &FrameBufferRTV);
}

void FRendererModule::CreateRasterizerState()
{
    D3D11_RASTERIZER_DESC rasterizerdesc = {};
    rasterizerdesc.FillMode = D3D11_FILL_SOLID;
    rasterizerdesc.CullMode = D3D11_CULL_BACK;

    Device->CreateRasterizerState(&rasterizerdesc, &RasterizerState);
}

void FRendererModule::SwapBuffer()
{
    SwapChain->Present(1, 0); // 1: VSync
}

void FRendererModule::CreateShader()
{
    ID3DBlob *vertexshaderCSO;
    ID3DBlob *pixelshaderCSO;

    D3DCompileFromFile(L"Engine/Shaders/Shader.hlsl", nullptr, nullptr, "mainVS", "vs_5_0", 0, 0,
                       &vertexshaderCSO, nullptr);

    Device->CreateVertexShader(vertexshaderCSO->GetBufferPointer(),
                               vertexshaderCSO->GetBufferSize(), nullptr, &SimpleVertexShader);

    D3DCompileFromFile(L"Engine/Shaders/Shader.hlsl", nullptr, nullptr, "mainPS", "ps_5_0", 0, 0,
                       &pixelshaderCSO, nullptr);

    Device->CreatePixelShader(pixelshaderCSO->GetBufferPointer(), pixelshaderCSO->GetBufferSize(),
                              nullptr, &SimplePixelShader);

    D3D11_INPUT_ELEMENT_DESC layout[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
    };

    Device->CreateInputLayout(layout, ARRAYSIZE(layout), vertexshaderCSO->GetBufferPointer(),
                              vertexshaderCSO->GetBufferSize(), &SimpleInputLayout);

    Stride = sizeof(FStaticMeshBuildVertex);

    vertexshaderCSO->Release();
    pixelshaderCSO->Release();

    // Picking Shaders
    ID3DBlob *pickingVSBlob;
    ID3DBlob *pickingPSBlob;

    D3DCompileFromFile(L"Engine/Shaders/Shader.hlsl", nullptr, nullptr, "pickingVS", "vs_5_0", 0, 0,
                       &pickingVSBlob, nullptr);
    Device->CreateVertexShader(pickingVSBlob->GetBufferPointer(), pickingVSBlob->GetBufferSize(),
                               nullptr, &PickingVertexShader);

    D3DCompileFromFile(L"Engine/Shaders/Shader.hlsl", nullptr, nullptr, "pickingPS", "ps_5_0", 0, 0,
                       &pickingPSBlob, nullptr);
    Device->CreatePixelShader(pickingPSBlob->GetBufferPointer(), pickingPSBlob->GetBufferSize(),
                              nullptr, &PickingPixelShader);

    pickingVSBlob->Release();
    pickingPSBlob->Release();
}

ID3D11Buffer *FRendererModule::CreateVertexBuffer(FStaticMeshBuildVertex *vertices, UINT byteWidth)
{
    // 2. Create a vertex buffer
    D3D11_BUFFER_DESC vertexbufferdesc = {};
    vertexbufferdesc.ByteWidth = byteWidth;
    vertexbufferdesc.Usage = D3D11_USAGE_IMMUTABLE; // will never be updated
    vertexbufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vertexbufferSRD = {vertices};

    ID3D11Buffer *vertexBuffer;

    Device->CreateBuffer(&vertexbufferdesc, &vertexbufferSRD, &vertexBuffer);

    return vertexBuffer;
}

void FRendererModule::CreateConstantBuffer()
{
    D3D11_BUFFER_DESC constantbufferdesc = {};
    constantbufferdesc.ByteWidth =
        sizeof(FConstants) + 0xf &
        0xfffffff0; // ensure constant buffer size is multiple of 16 bytes
    constantbufferdesc.Usage = D3D11_USAGE_DYNAMIC; // will be updated from CPU every frame
    constantbufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    constantbufferdesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

    Device->CreateBuffer(&constantbufferdesc, nullptr, &ConstantBuffer);

    // Picking Constant Buffer
    D3D11_BUFFER_DESC pickingConstantDesc = {};
    pickingConstantDesc.ByteWidth = sizeof(FPickingConstants) + 0xf & 0xfffffff0;
    pickingConstantDesc.Usage = D3D11_USAGE_DYNAMIC;
    pickingConstantDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    pickingConstantDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

    Device->CreateBuffer(&pickingConstantDesc, nullptr, &PickingConstantBuffer);
}

void FRendererModule::Prepare()
{
    DeviceContext->ClearRenderTargetView(FrameBufferRTV, ClearColor);

    if (DepthStencilView)
    {
        DeviceContext->ClearDepthStencilView(DepthStencilView,
                                             D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
    }

    DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    DeviceContext->RSSetViewports(1, &ViewportInfo);
    DeviceContext->RSSetState(RasterizerState);

    DeviceContext->OMSetRenderTargets(1, &FrameBufferRTV, DepthStencilView);
    DeviceContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);

    if (DepthStencilState)
    {
        DeviceContext->OMSetDepthStencilState(DepthStencilState, 0);
    }
}

void FRendererModule::PrepareShader()
{
    DeviceContext->VSSetShader(SimpleVertexShader, nullptr, 0);
    DeviceContext->PSSetShader(SimplePixelShader, nullptr, 0);
    DeviceContext->IASetInputLayout(SimpleInputLayout);

    if (ConstantBuffer)
    {
        DeviceContext->VSSetConstantBuffers(0, 1, &ConstantBuffer);
    }
}

void FRendererModule::RenderPrimitive(ID3D11Buffer *pBuffer, UINT numVertices)
{
    UINT offset = 0;
    DeviceContext->IASetVertexBuffers(0, 1, &pBuffer, &Stride, &offset);

    DeviceContext->Draw(numVertices, 0);
}

void FRendererModule::UpdateConstant(const FMatrix &mvp, const FVector4 Color)
{
    if (ConstantBuffer)
    {
        D3D11_MAPPED_SUBRESOURCE constantbufferMSR;

        DeviceContext->Map(ConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0,
                           &constantbufferMSR); // update constant buffer every frame
        FConstants *constants = (FConstants *)constantbufferMSR.pData;
        {
            constants->MVP = mvp;
            constants->Color = Color;
        }
        DeviceContext->Unmap(ConstantBuffer, 0);
    }
}

void FRendererModule::CreateDepthStencilBuffer()
{
    D3D11_TEXTURE2D_DESC DepthDesc = {};
    DepthDesc.Width = (UINT)ViewportInfo.Width;
    DepthDesc.Height = (UINT)ViewportInfo.Height;
    DepthDesc.MipLevels = 1;
    DepthDesc.ArraySize = 1;
    DepthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    DepthDesc.SampleDesc.Count = 1;
    DepthDesc.SampleDesc.Quality = 0;
    DepthDesc.Usage = D3D11_USAGE_DEFAULT;
    DepthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    DepthDesc.CPUAccessFlags = 0;
    DepthDesc.MiscFlags = 0;

    Device->CreateTexture2D(&DepthDesc, nullptr, &DepthStencilBuffer);

    D3D11_DEPTH_STENCIL_VIEW_DESC DsvDesc = {};
    DsvDesc.Format = DepthDesc.Format;
    DsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    DsvDesc.Texture2D.MipSlice = 0;

    Device->CreateDepthStencilView(DepthStencilBuffer, &DsvDesc, &DepthStencilView);
}

void FRendererModule::CreateDepthStencilState()
{
    D3D11_DEPTH_STENCIL_DESC DepthStencilDesc = {};
    DepthStencilDesc.DepthEnable = TRUE;
    DepthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    DepthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS;

    DepthStencilDesc.StencilEnable = FALSE;
    DepthStencilDesc.StencilReadMask = D3D11_DEFAULT_STENCIL_READ_MASK;
    DepthStencilDesc.StencilWriteMask = D3D11_DEFAULT_STENCIL_WRITE_MASK;

    Device->CreateDepthStencilState(&DepthStencilDesc, &DepthStencilState);
}

void FRendererModule::Release()
{
    DeviceContext->OMSetRenderTargets(0, nullptr, nullptr);

    if (PickingFence)
    {
        PickingFence->Release();
        PickingFence = nullptr;
    }

    ReleasePickingResources();
    ReleaseDepthStencilState();
    ReleaseRasterizerState();
    ReleaseDepthStencilBuffer();
    ReleaseFrameBuffer();
    ReleaseDeviceAndSwapChain();
}

void FRendererModule::ReleaseDeviceAndSwapChain()
{
    if (DeviceContext)
    {
        DeviceContext->Flush();
    }

    if (SwapChain)
    {
        SwapChain->Release();
        SwapChain = nullptr;
    }

    if (Device)
    {
        Device->Release();
        Device = nullptr;
    }

    if (DeviceContext)
    {
        DeviceContext->Release();
        DeviceContext = nullptr;
    }
}

void FRendererModule::ReleaseShader()
{
    if (SimpleInputLayout)
    {
        SimpleInputLayout->Release();
        SimpleInputLayout = nullptr;
    }

    if (SimplePixelShader)
    {
        SimplePixelShader->Release();
        SimplePixelShader = nullptr;
    }

    if (SimpleVertexShader)
    {
        SimpleVertexShader->Release();
        SimpleVertexShader = nullptr;
    }

    if (PickingVertexShader)
    {
        PickingVertexShader->Release();
        PickingVertexShader = nullptr;
    }

    if (PickingPixelShader)
    {
        PickingPixelShader->Release();
        PickingPixelShader = nullptr;
    }
}

void FRendererModule::ReleaseRasterizerState()
{
    if (RasterizerState)
    {
        RasterizerState->Release();
        RasterizerState = nullptr;
    }
}

void FRendererModule::ReleaseFrameBuffer()
{
    if (FrameBuffer)
    {
        FrameBuffer->Release();
        FrameBuffer = nullptr;
    }

    if (FrameBufferRTV)
    {
        FrameBufferRTV->Release();
        FrameBufferRTV = nullptr;
    }
}

void FRendererModule::ReleaseDepthStencilBuffer()
{
    if (DepthStencilView)
    {
        DepthStencilView->Release();
        DepthStencilView = nullptr;
    }

    if (DepthStencilBuffer)
    {
        DepthStencilBuffer->Release();
        DepthStencilBuffer = nullptr;
    }
}

void FRendererModule::ReleaseDepthStencilState()
{
    if (DepthStencilState)
    {
        DepthStencilState->Release();
        DepthStencilState = nullptr;
    }
}

void FRendererModule::ReleaseConstantBuffer()
{
    if (ConstantBuffer)
    {
        ConstantBuffer->Release();
        ConstantBuffer = nullptr;
    }

    if (PickingConstantBuffer)
    {
        PickingConstantBuffer->Release();
        PickingConstantBuffer = nullptr;
    }
}

void FRendererModule::OnWindowResized(int32 InWidth, int32 InHeight)
{
    if (InWidth == 0 || InHeight == 0)
    {
        return;
    }

    if (SwapChain == nullptr)
    {
        return;
    }

    DeviceContext->OMSetRenderTargets(0, nullptr, nullptr);

    ReleasePickingResources();
    ReleaseDepthStencilBuffer();
    ReleaseFrameBuffer();

    HRESULT hr = SwapChain->ResizeBuffers(0, (UINT)InWidth, (UINT)InHeight, DXGI_FORMAT_UNKNOWN, 0);
    if (FAILED(hr))
    {
        return;
    }
    ViewportInfo.Width = (float)InWidth;
    ViewportInfo.Height = (float)InHeight;

    CreateFrameBuffer();
    CreateDepthStencilBuffer();
    CreatePickingResources();
}

void FRendererModule::CreatePickingResources()
{
    // Picking Texture (R32_UINT)
    D3D11_TEXTURE2D_DESC texDesc = {};
    texDesc.Width = (UINT)ViewportInfo.Width;
    texDesc.Height = (UINT)ViewportInfo.Height;
    texDesc.MipLevels = 1;
    texDesc.ArraySize = 1;
    texDesc.Format = DXGI_FORMAT_R32_UINT;
    texDesc.SampleDesc.Count = 1;
    texDesc.SampleDesc.Quality = 0;
    texDesc.Usage = D3D11_USAGE_DEFAULT;
    texDesc.BindFlags = D3D11_BIND_RENDER_TARGET;
    texDesc.CPUAccessFlags = 0;
    texDesc.MiscFlags = 0;

    Device->CreateTexture2D(&texDesc, nullptr, &PickingTexture);

    // Picking RTV
    D3D11_RENDER_TARGET_VIEW_DESC rtvDesc = {};
    rtvDesc.Format = texDesc.Format;
    rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
    rtvDesc.Texture2D.MipSlice = 0;

    Device->CreateRenderTargetView(PickingTexture, &rtvDesc, &PickingRTV);

    // Picking Depth Buffer
    D3D11_TEXTURE2D_DESC depthDesc = {};
    depthDesc.Width = (UINT)ViewportInfo.Width;
    depthDesc.Height = (UINT)ViewportInfo.Height;
    depthDesc.MipLevels = 1;
    depthDesc.ArraySize = 1;
    depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthDesc.SampleDesc.Count = 1;
    depthDesc.SampleDesc.Quality = 0;
    depthDesc.Usage = D3D11_USAGE_DEFAULT;
    depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    depthDesc.CPUAccessFlags = 0;
    depthDesc.MiscFlags = 0;

    Device->CreateTexture2D(&depthDesc, nullptr, &PickingDepthBuffer);

    // Picking DSV
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
    dsvDesc.Format = depthDesc.Format;
    dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    dsvDesc.Texture2D.MipSlice = 0;
    Device->CreateDepthStencilView(PickingDepthBuffer, &dsvDesc, &PickingDSV);

    D3D11_TEXTURE2D_DESC pixelReadbackDesc = {};
    pixelReadbackDesc.Width = 1;
    pixelReadbackDesc.Height = 1;
    pixelReadbackDesc.MipLevels = 1;
    pixelReadbackDesc.ArraySize = 1;
    pixelReadbackDesc.Format = DXGI_FORMAT_R32_UINT;
    pixelReadbackDesc.SampleDesc.Count = 1;
    pixelReadbackDesc.SampleDesc.Quality = 0;
    pixelReadbackDesc.Usage = D3D11_USAGE_STAGING;
    pixelReadbackDesc.BindFlags = 0;
    pixelReadbackDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    pixelReadbackDesc.MiscFlags = 0;

    Device->CreateTexture2D(&pixelReadbackDesc, nullptr, &PickingReadbackPixel);
}

void FRendererModule::ReleasePickingResources()
{
    if (PickingTexture)
    {
        PickingTexture->Release();
        PickingTexture = nullptr;
    }
    if (PickingRTV)
    {
        PickingRTV->Release();
        PickingRTV = nullptr;
    }
    if (PickingDepthBuffer)
    {
        PickingDepthBuffer->Release();
        PickingDepthBuffer = nullptr;
    }
    if (PickingDSV)
    {
        PickingDSV->Release();
        PickingDSV = nullptr;
    }
    //if (PickingReadbackTexture)
    //{
    //    PickingReadbackTexture->Release();
    //    PickingReadbackTexture = nullptr;
    //}
    if (PickingReadbackPixel)
    {
        PickingReadbackPixel->Release();
        PickingReadbackPixel = nullptr;
    }
}

void FRendererModule::RenderPickingPass()
{
    if (!GSceneView || !Scene)
        return;

    // Set Viewport
    DeviceContext->RSSetViewports(1, &ViewportInfo);

    // Set Render Target
    DeviceContext->OMSetRenderTargets(1, &PickingRTV, PickingDSV);

    // Clear
    const float ClearValues[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    DeviceContext->ClearRenderTargetView(PickingRTV, ClearValues);
    DeviceContext->ClearDepthStencilView(PickingDSV, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f,
                                         0);

    // Set State
    DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    DeviceContext->RSSetState(RasterizerState);
    DeviceContext->OMSetDepthStencilState(DepthStencilState, 0);
    DeviceContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);

    // Set Shaders
    DeviceContext->VSSetShader(PickingVertexShader, nullptr, 0);
    DeviceContext->PSSetShader(PickingPixelShader, nullptr, 0);
    DeviceContext->IASetInputLayout(SimpleInputLayout);

    if (PickingConstantBuffer)
    {
        DeviceContext->VSSetConstantBuffers(1, 1, &PickingConstantBuffer);
        DeviceContext->PSSetConstantBuffers(1, 1, &PickingConstantBuffer);
    }

    FMatrix v = GSceneView->GetViewMatrix();
    FMatrix p = GSceneView->GetProjectionMatrix();

    for (FPrimitiveSceneProxy *PrimitiveSceneProxy : Scene->Primitives)
    {
        FStaticMeshSceneProxy *StaticMeshSceneProxy =
            static_cast<FStaticMeshSceneProxy *>(PrimitiveSceneProxy);

        FMatrix m = FMatrix::Identity;
        // Basic scaling as in BeginRendering
        m.M[0][0] = 10.0f;
        m.M[1][1] = 10.0f;
        m.M[2][2] = 10.0f;
        m.M[3][0] = StaticMeshSceneProxy->Location->X;
        m.M[3][1] = StaticMeshSceneProxy->Location->Y;
        m.M[3][2] = StaticMeshSceneProxy->Location->Z;

        FMatrix MVP = m * v * p;

        // Update Picking Constant Buffer
        D3D11_MAPPED_SUBRESOURCE ms;
        if (SUCCEEDED(
                DeviceContext->Map(PickingConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &ms)))
        {
            FPickingConstants *constants = (FPickingConstants *)ms.pData;
            constants->MVP = MVP;
            constants->ObjectId = StaticMeshSceneProxy->PickId;
            DeviceContext->Unmap(PickingConstantBuffer, 0);
        }

        RenderPrimitive(StaticMeshSceneProxy->RenderData->VertexBuffer,
                        StaticMeshSceneProxy->RenderData->VertexNum);
    }

    // Reset Render Target to Main
    DeviceContext->OMSetRenderTargets(1, &FrameBufferRTV, DepthStencilView);
}

uint32 FRendererModule::ReadPickingId(int32 MouseX, int32 MouseY)
{
    if (MouseX < 0 || MouseX >= (int32)ViewportInfo.Width || MouseY < 0 ||
        MouseY >= (int32)ViewportInfo.Height)
        return 0;

    if (!PickingTexture || !PickingReadbackPixel)
        return 0;

    D3D11_BOX srcBox = {};
    srcBox.left = (UINT)MouseX;
    srcBox.right = (UINT)MouseX + 1;
    srcBox.top = (UINT)MouseY;
    srcBox.bottom = (UINT)MouseY + 1;
    srcBox.front = 0;
    srcBox.back = 1;

    DeviceContext->CopySubresourceRegion(PickingReadbackPixel, 0, 0, 0, 0, PickingTexture, 0,
                                         &srcBox);

    D3D11_MAPPED_SUBRESOURCE ms = {};
    HRESULT                  hr = DeviceContext->Map(PickingReadbackPixel, 0, D3D11_MAP_READ,
                                                     D3D11_MAP_FLAG_DO_NOT_WAIT, &ms);
    if (hr == DXGI_ERROR_WAS_STILL_DRAWING)
    {
        // 즉시 클릭 결과가 필요한 현재 구조에서는 fallback 필요
        DeviceContext->Flush();

        hr = DeviceContext->Map(PickingReadbackPixel, 0, D3D11_MAP_READ, 0, &ms);
        if (FAILED(hr))
        {
            return LastPickedId;
        }
    }
    else if (FAILED(hr))
    {
        return LastPickedId;
    }

    const uint32 *pPixel = (const uint32 *)ms.pData;
    LastPickedId = *pPixel;
    DeviceContext->Unmap(PickingReadbackPixel, 0);

    return LastPickedId;
}

void FRendererModule::RequestPick(int32 MouseX, int32 MouseY)
{
    if (!PickingTexture || !PickingReadbackPixel || !PickingFence)
        return;

    if (MouseX < 0 || MouseX >= (int32)ViewportInfo.Width || MouseY < 0 ||
        MouseY >= (int32)ViewportInfo.Height)
    {
        LastPickedId = 0;
        bPickRequestPending = false;
        return;
    }

    RenderPickingPass();

    D3D11_BOX srcBox = {};
    srcBox.left = (UINT)MouseX;
    srcBox.right = (UINT)MouseX + 1;
    srcBox.top = (UINT)MouseY;
    srcBox.bottom = (UINT)MouseY + 1;
    srcBox.front = 0;
    srcBox.back = 1;

    DeviceContext->CopySubresourceRegion(PickingReadbackPixel, 0, 0, 0, 0, PickingTexture, 0,
                                         &srcBox);
    DeviceContext->End(PickingFence);

    bPickRequestPending = true;
}

bool FRendererModule::TryConsumePickResult(uint32 &OutPickId)
{
    if (!bPickRequestPending || !PickingFence || !PickingReadbackPixel)
        return false;

    const HRESULT fenceHr =
        DeviceContext->GetData(PickingFence, nullptr, 0, D3D11_ASYNC_GETDATA_DONOTFLUSH);
    if (fenceHr != S_OK)
        return false; // 아직 GPU 작업 미완료

    D3D11_MAPPED_SUBRESOURCE ms = {};
    const HRESULT            mapHr = DeviceContext->Map(PickingReadbackPixel, 0, D3D11_MAP_READ,
                                                        D3D11_MAP_FLAG_DO_NOT_WAIT, &ms);
    if (FAILED(mapHr))
        return false;

    LastPickedId = *(const uint32 *)ms.pData;
    DeviceContext->Unmap(PickingReadbackPixel, 0);

    bPickRequestPending = false;
    OutPickId = LastPickedId;
    return true;
}
