#pragma once
#include <windows.h>
#include "Engine/Source/Runtime/Renderer/Public/RendererModule.h"
#include "Engine/Source/Runtime/Core/CoreGlobals.h"
#include "Engine/Source/Editor/EditorViewportClient.h"
#include "Engine/Extras/Sphere.h"
#include "Engine/Extras/Cube.h"
#include "Engine/Source/Runtime/Engine/Public/StaticMeshSceneProxy.h"
// Renderer 내부이므로 Private OK
#include "Engine/Source/Runtime/Renderer/Private/ScenePrivate.h"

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

    Create(hWnd);
    CreateShader();
    CreateConstantBuffer();

    TestVertexBuffer = CreateVertexBuffer(sphere_vertices, sizeof(sphere_vertices));
    QueryPerformanceFrequency(&Frequency);
}

void FRendererModule::ShutdownModule()
{
    ReleaseVertexBuffer(TestVertexBuffer);
    ReleaseConstantBuffer();
    ReleaseShader();
    Release();
}

void FRendererModule::BeginRendering(FScene *Scene)
{
    MSG msg;
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg); DispatchMessage(&msg);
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
    //UpdateConstant(World, View.GetTranspose(), Proj.GetTranspose(), Color);
    RenderPrimitive(TestVertexBuffer, sizeof(sphere_vertices) / sizeof(sphere_vertices[0]));

    SwapBuffer();
}
