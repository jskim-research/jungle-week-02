#include <windows.h>
#include "Engine/Source/Runtime/Launch/Public/LaunchEngineLoop.h"
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"

#pragma comment(lib, "user32")
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler")

#include <d3d11.h>
#include <d3dcompiler.h>
#include <vector>

FEngineLoop GEngineLoop;

int32 Main(const TCHAR* CmdLine)
{
    GEngineLoop.Init();
    while (!GEngineLoop.IsExit())
    {
        GEngineLoop.Tick();
    }

    return 0;
}

int32 LaunchWindowsStartup(HINSTANCE hInInstance, HINSTANCE hPrevInstance, char*, int32 nCmdShow, const TCHAR* CmdLine)
{
    int32 ErrorLevel = Main(CmdLine);
    return ErrorLevel;
}


int32 WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int32 nShowCmd)
{
    int32 Result = LaunchWindowsStartup(hInstance, hPrevInstance, lpCmdLine, nShowCmd, nullptr);

    return 0;
}