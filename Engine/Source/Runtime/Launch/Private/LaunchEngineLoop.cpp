#include "Engine/Source/Runtime/Launch/Public/LaunchEngineLoop.h"
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"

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

FEngineLoop::FEngineLoop()
{ }

int32 FEngineLoop::PreInit(const TCHAR* CmdLine)
{
    return 0;
}

int32 FEngineLoop::Init()
{
    return 0;
}

void FEngineLoop::Exit()
{ 
    bIsExit = true; 
}

void FEngineLoop::Tick() 
{

}
