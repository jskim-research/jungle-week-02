#pragma once
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler")

#include <d3d11.h>
#include <d3dcompiler.h>
#include "Engine/Source/Runtime/Core/Public/Math/FVector.h"
#include "Engine/Source/Runtime/Core/Public/Math/FVector4.h"
#include "Engine/Source/Runtime/Core/Public/Math/FMatrix.h"
#include "Engine/Source/Runtime/Engine/Public/Components.h"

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
    FMatrix  World;
    FMatrix  View;
    FMatrix  Projection;
    FVector4 Color;
};

class FRendererModule
{
public:
    // 엔진 초기화 시 호출
    void StartupModule(HINSTANCE hInstance);

    // 엔진 종료 시 호출
    void ShutdownModule();

    // CPU에서 준비된 Scene/Views를 렌더링 준비
    // Scene/Views 는 향후 추가될 때 수정
    // 또한 CommandList 를 RHI 한테 보내야 하는데 이 부분도 당장은 바로 DrawCall 하는 것으로 함
    void BeginRendering(FScene* Scene);

public:
    void Create(HWND hWindow)
    {
        CreateDeviceAndSwapChain(hWindow);

        CreateFrameBuffer();

        CreateRasterizerState();
    }

    void CreateDeviceAndSwapChain(HWND hWindow)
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

        ViewportInfo = {0.0f,
                        0.0f,
                        (float)swapchaindesc.BufferDesc.Width,
                        (float)swapchaindesc.BufferDesc.Height,
                        0.0f,
                        1.0f};
    }

    void CreateFrameBuffer()
    {
        SwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void **)&FrameBuffer);

        D3D11_RENDER_TARGET_VIEW_DESC framebufferRTVdesc = {};
        framebufferRTVdesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
        framebufferRTVdesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;

        Device->CreateRenderTargetView(FrameBuffer, &framebufferRTVdesc, &FrameBufferRTV);
    }

    void CreateRasterizerState()
    {
        D3D11_RASTERIZER_DESC rasterizerdesc = {};
        rasterizerdesc.FillMode = D3D11_FILL_SOLID;
        rasterizerdesc.CullMode = D3D11_CULL_BACK;

        Device->CreateRasterizerState(&rasterizerdesc, &RasterizerState);
    }

    void SwapBuffer()
    {
        SwapChain->Present(1, 0); // 1: VSync
    }

    void CreateShader()
    {
        ID3DBlob *vertexshaderCSO;
        ID3DBlob *pixelshaderCSO;

        D3DCompileFromFile(L"Engine/Shaders/Shader.hlsl", nullptr, nullptr, "mainVS", "vs_5_0", 0, 0,
                           &vertexshaderCSO, nullptr);

        Device->CreateVertexShader(vertexshaderCSO->GetBufferPointer(),
                                   vertexshaderCSO->GetBufferSize(), nullptr, &SimpleVertexShader);

        D3DCompileFromFile(L"Engine/Shaders/Shader.hlsl", nullptr, nullptr, "mainPS", "ps_5_0", 0, 0,
                           &pixelshaderCSO, nullptr);

        Device->CreatePixelShader(pixelshaderCSO->GetBufferPointer(),
                                  pixelshaderCSO->GetBufferSize(), nullptr, &SimplePixelShader);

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

    ID3D11Buffer *CreateVertexBuffer(FStaticMeshBuildVertex *vertices, UINT byteWidth)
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

    void CreateConstantBuffer()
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

    // 테스트 용
    ID3D11Buffer* CreateTriangleBuffer()
    {
        FStaticMeshBuildVertex Vertices[3] = {
            {-0.75f, -0.75f, 0.0f, 1, 0, 0, 1}, // 좌하
            {0.0f, 0.75f, 0.0f, 0, 1, 0, 1},    // 상
            {0.75f, -0.75f, 0.0f, 0, 0, 1, 1}   // 우하
        };

        return CreateVertexBuffer(Vertices, sizeof(Vertices));
    }

    void Prepare()
    {
        DeviceContext->ClearRenderTargetView(FrameBufferRTV, ClearColor);

        DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        DeviceContext->RSSetViewports(1, &ViewportInfo);
        DeviceContext->RSSetState(RasterizerState);

        DeviceContext->OMSetRenderTargets(1, &FrameBufferRTV, nullptr);
        DeviceContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);
    }

    void PrepareShader()
    {
        DeviceContext->VSSetShader(SimpleVertexShader, nullptr, 0);
        DeviceContext->PSSetShader(SimplePixelShader, nullptr, 0);
        DeviceContext->IASetInputLayout(SimpleInputLayout);

        if (ConstantBuffer)
        {
            DeviceContext->VSSetConstantBuffers(0, 1, &ConstantBuffer);
        }
    }

    void RenderPrimitive(ID3D11Buffer *pBuffer, UINT numVertices)
    {
        UINT offset = 0;
        DeviceContext->IASetVertexBuffers(0, 1, &pBuffer, &Stride, &offset);

        DeviceContext->Draw(numVertices, 0);
    }

    void UpdateConstant(const FMatrix &World, const FMatrix &View, const FMatrix &Projection,
                        const FVector4 Color)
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

    void Release()
    {
        RasterizerState->Release();

        DeviceContext->OMSetRenderTargets(0, nullptr, nullptr);

        ReleaseFrameBuffer();
        ReleaseDeviceAndSwapChain();
    }

    void ReleaseDeviceAndSwapChain()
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

    void ReleaseShader()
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

    void ReleaseRasterizerState()
    {
        if (RasterizerState)
        {
            RasterizerState->Release();
            RasterizerState = nullptr;
        }
    }

    void ReleaseFrameBuffer()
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

    void ReleaseVertexBuffer(ID3D11Buffer *vertexBuffer) { vertexBuffer->Release(); }

    void ReleaseConstantBuffer()
    {
        if (ConstantBuffer)
        {
            ConstantBuffer->Release();
            ConstantBuffer = nullptr;
        }
    }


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

    ID3D11Buffer *ConstantBuffer = nullptr;

    LARGE_INTEGER StartTime, EndTime, Frequency;
    ID3D11Buffer *TestVertexBuffer = nullptr;
};