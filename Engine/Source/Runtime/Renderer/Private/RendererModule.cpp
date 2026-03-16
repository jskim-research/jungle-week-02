#pragma once
#include "Engine/Source/Runtime/Renderer/Public/RendererModule.h"
#include "Engine/Extras/Cube.h"
#include "Engine/Extras/Sphere.h"
#include "Engine/Source/Editor/public/EditorViewport.h"
#include "Engine/Source/Runtime/Core/CoreGlobals.h"
#include "Engine/Source/Runtime/Engine/Public/StaticMeshSceneProxy.h"
#include "Engine/Source/ThirdParty/imgui/imgui_impl_win32.h"
#include "Scene.h"
#include "UIManager.h"
#include "imgui.h"
#include <Windows.h>
//Test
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
    TestVertexBuffer = CreateVertexBuffer(cube_vertices, sizeof(cube_vertices));
    TestVertexNum = sizeof(cube_vertices) / sizeof(cube_vertices[0]);
    QueryPerformanceFrequency(&Frequency);

    Scene = new FScene;
}

void FRendererModule::ShutdownModule()
{
    SUIManager::Get().Shutdown();
    ReleaseVertexBuffer(TestVertexBuffer);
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

    FMatrix v = FMatrix::Identity;
    FMatrix p = FMatrix::Identity;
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

            UpdateConstant(m.GetTranspose(), v.GetTranspose(), p.GetTranspose(), Color);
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
}

ID3D11Buffer *FRendererModule::CreateTriangleBuffer()
{
    FStaticMeshBuildVertex Vertices[3] = {
        {-0.75f, -0.75f, 0.0f, 1, 0, 0, 1}, // 좌하
        {0.0f, 0.75f, 0.0f, 0, 1, 0, 1},    // 상
        {0.75f, -0.75f, 0.0f, 0, 0, 1, 1}   // 우하
    };

    return CreateVertexBuffer(Vertices, sizeof(Vertices));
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

void FRendererModule::UpdateConstant(const FMatrix &World, const FMatrix &View,
                                     const FMatrix &Projection, const FVector4 Color)
{
    if (ConstantBuffer)
    {
        D3D11_MAPPED_SUBRESOURCE constantbufferMSR;

        DeviceContext->Map(ConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0,
                           &constantbufferMSR); // update constant buffer every frame
        FConstants *constants = (FConstants *)constantbufferMSR.pData;
        {
            constants->World = World;
            constants->View = View;
            constants->Projection = Projection;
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
}
