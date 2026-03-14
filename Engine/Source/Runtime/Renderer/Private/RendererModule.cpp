#pragma once
#include <windows.h>
#include "Engine/Source/Runtime/Renderer/Public/RendererModule.h"
#include "Engine/Source/Runtime/Core/CoreGlobals.h"
#include "Engine/Source/Editor/Public/Camera/EditorViewportClient.h"

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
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

    FVertexSimple Vertices[3] = {
        {-0.75f, -0.75f, 0.0f, 1, 0, 0, 1}, // 좌하
        {0.0f, 0.75f, 0.0f, 0, 1, 0, 1},    // 상
        {0.75f, -0.75f, 0.0f, 0, 0, 1, 1}   // 우하
    };

    Create(hWnd);
    CreateShader();
    CreateConstantBuffer();

    TestVertexBuffer = CreateVertexBuffer(Vertices, sizeof(Vertices));

    QueryPerformanceFrequency(&Frequency);
}

void FRendererModule::ShutdownModule()
{
    ReleaseVertexBuffer(TestVertexBuffer);
    ReleaseConstantBuffer();
    ReleaseShader();
    Release();
}

void FRendererModule::BeginRendering()
{
    MSG msg;
    //double ElapsedTime = 0;

    //테스트//
    static LARGE_INTEGER PrevTime;
    static bool          bTimeInit = false;
    if (!bTimeInit)
    {
        QueryPerformanceCounter(&PrevTime);
        bTimeInit = true;
    }

    LARGE_INTEGER CurrentTime;
    QueryPerformanceCounter(&CurrentTime);

    // Frequency는 StartupModule에서 구해둔 멤버 변수라고 가정합니다.
    double ElapsedTime = static_cast<double>(CurrentTime.QuadPart - PrevTime.QuadPart) /
                         static_cast<double>(Frequency.QuadPart);
    PrevTime = CurrentTime;
    static CEditorViewportClient ViewportClient;
    static bool                  bCamInit = false;
    if (!bCamInit)
    {
        bCamInit = true;
    }

    auto &CamInput = ViewportClient.GetMutableInput();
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

    Prepare();
    PrepareShader();
    //테스트
    FMatrix World;
    World.SetIdentity();
    FMatrix v = ViewportClient.BuildViewMatrix();
    FMatrix p = ViewportClient.BuildProjectionMatrix(1024, 1024);
    FVector c = FVector(1.0f, 1.0f, 1.0f);
    //
    UpdateConstant(World.GetTranspose(), v.GetTranspose(), p.GetTranspose(), c);
    RenderPrimitive(TestVertexBuffer, 3);
    SwapBuffer();

}
