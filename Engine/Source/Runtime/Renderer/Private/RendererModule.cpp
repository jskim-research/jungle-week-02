#pragma once
#include "Engine/Source/Runtime/Renderer/Public/RendererModule.h"
#include "Engine/Extras/Sphere.h"
#include "Engine/Source/Editor/Public/Camera/CEditorViewportClient.h"
#include "Engine/Source/Runtime/Core/CoreGlobals.h"
#include "Engine/Source/Runtime/Engine/Public/StaticMeshSceneProxy.h"
#include "Engine/Source/ThirdParty/imgui/imgui_impl_win32.h"
#include "Scene.h"
#include "UIManager.h"
#include "imgui.h"
#include <Windows.h>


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
    TestVertexBuffer = CreateVertexBuffer(sphere_vertices, sizeof(sphere_vertices));
    QueryPerformanceFrequency(&Frequency);
}

void FRendererModule::ShutdownModule()
{
    SUIManager::Get().Shutdown();
    ReleaseVertexBuffer(TestVertexBuffer);
    ReleaseConstantBuffer();
    ReleaseShader();
    Release();
}

void FRendererModule::BeginRendering(FScene *Scene)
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
    //

    double ElapsedTime = static_cast<double>(CurrentTime.QuadPart - PrevTime.QuadPart) /
                         static_cast<double>(Frequency.QuadPart);

    // 테스트
    PrevTime = CurrentTime;
    static CEditorViewportClient ViewportClient;
    auto                        &CamInput = ViewportClient.GetMutableInput();
    CamInput.MoveForward = 0.0f;
    CamInput.MoveRight = 0.0f;
    CamInput.MoveUpWorld = 0.0f;

    if (GetAsyncKeyState('W') & 0x8000)
        CamInput.MoveForward = 1.0f;
    if (GetAsyncKeyState('S') & 0x8000)
        CamInput.MoveForward = -1.0f;
    if (GetAsyncKeyState('A') & 0x8000)
        CamInput.MoveRight = -1.0f;
    if (GetAsyncKeyState('D') & 0x8000)
        CamInput.MoveRight = 1.0f;
    if (GetAsyncKeyState('Q') & 0x8000)
        CamInput.MoveUpWorld = -1.0f;
    if (GetAsyncKeyState('E') & 0x8000)
        CamInput.MoveUpWorld = 1.0f;
    static POINT PrevMousePos;
    static bool  bPrevMouseInit = false;
    POINT        CurMousePos;
    if (!GetCursorPos(&CurMousePos))
    {
        CurMousePos.x = CurMousePos.y = 0;
    }
    if (!bPrevMouseInit)
    {
        PrevMousePos = CurMousePos;
        bPrevMouseInit = true;
    }

    if (GetAsyncKeyState(VK_MBUTTON) & 0x8000)
    {
        CamInput.bPan = true;
        const float MousePanSensitivity = 0.1f;
        CamInput.PanX = static_cast<float>(CurMousePos.x - PrevMousePos.x) * MousePanSensitivity;
        CamInput.PanY = static_cast<float>(CurMousePos.y - PrevMousePos.y) * MousePanSensitivity;
    }
    else
    {
        CamInput.bPan = false;
        CamInput.PanX = 0.0f;
        CamInput.PanY = 0.0f;
    }
    if (GetAsyncKeyState(VK_RBUTTON) & 0x8000)
    {
        CamInput.bMouseLook = true;
        const float MouseLookSensitivity = 0.25f;
        CamInput.YawDelta =
            static_cast<float>(CurMousePos.x - PrevMousePos.x) * MouseLookSensitivity;
        CamInput.PitchDelta =
            static_cast<float>(CurMousePos.y - PrevMousePos.y) * MouseLookSensitivity;
    }
    else
    {
        CamInput.bMouseLook = false;
        CamInput.YawDelta = 0.0f;
        CamInput.PitchDelta = 0.0f;
    }
    PrevMousePos = CurMousePos;

    ViewportClient.Tick(static_cast<float>(ElapsedTime));
    //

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

    // 테스트
    static float TotalTime = 0.0f;
    TotalTime += static_cast<float>(ElapsedTime);

    FMatrix World;
    World.SetIdentity();
    float Scale = 200.0f;
    World.M[0][0] = Scale;
    World.M[1][1] = Scale;
    World.M[2][2] = Scale;
    World.M[3][3] = 1.0f;

    FMatrix  View = ViewportClient.BuildViewMatrix();
    FMatrix  Proj = ViewportClient.BuildProjectionMatrix(1024, 1024);
    FVector4 Color = FVector4(1.0f, 1.0f, 1.0f, 1.0f);
    //

    UpdateConstant(World, View.GetTranspose(), Proj.GetTranspose(), Color);
    RenderPrimitive(TestVertexBuffer, sizeof(sphere_vertices) / sizeof(sphere_vertices[0]));

    SUIManager::Get().BeginFrame();
    SUIManager::Get().RenderAll();
    SUIManager::Get().EndFrame();

    SwapBuffer();
}

void FRendererModule::Create(HWND hWindow)
{
    CreateDeviceAndSwapChain(hWindow);

    CreateFrameBuffer();

    CreateRasterizerState();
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

    DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    DeviceContext->RSSetViewports(1, &ViewportInfo);
    DeviceContext->RSSetState(RasterizerState);

    DeviceContext->OMSetRenderTargets(1, &FrameBufferRTV, nullptr);
    DeviceContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);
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

void FRendererModule::Release()
{
    RasterizerState->Release();

    DeviceContext->OMSetRenderTargets(0, nullptr, nullptr);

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

void FRendererModule::ReleaseConstantBuffer()
{
    if (ConstantBuffer)
    {
        ConstantBuffer->Release();
        ConstantBuffer = nullptr;
    }
}
