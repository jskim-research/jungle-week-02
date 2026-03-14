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

void FRendererModule::StartupModule(HINSTANCE hInstance)
{
    WCHAR WindowClass[] = L"JungleWindowClass";

    WCHAR Title[] = L"Game Tech Lab";

    WNDCLASSW wndclass = {0, WndProc, 0, 0, 0, 0, 0, 0, 0, WindowClass};

    RegisterClassW(&wndclass);

    HWND hWnd = CreateWindowExW(0, WindowClass, Title, WS_POPUP | WS_VISIBLE | WS_OVERLAPPEDWINDOW,
                                CW_USEDEFAULT, CW_USEDEFAULT, 1024, 1024, nullptr, nullptr,
                                hInstance, nullptr);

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
