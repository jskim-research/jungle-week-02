#include <windows.h>
#include "Engine/Source/Runtime/Launch/Public/LaunchEngineLoop.h"
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"
#include "Engine/Source/Runtime/Core/CoreGlobals.h"

#pragma comment(lib, "user32")
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler")

#include <d3d11.h>
#include <d3dcompiler.h>
#include <vector>

FEngineLoop GEngineLoop;

int32 Main(const TCHAR* CmdLine)
{
    LARGE_INTEGER StartTime, EndTime, Frequency;
    double        ElapsedTime = 0.0;
    bool          bLimitFrame = false;
    const int32   TargetFPS = 60;

    GEngineLoop.Init();

    QueryPerformanceFrequency(&Frequency);

    while (!IsEngineExitRequested())
    {
        QueryPerformanceCounter(&StartTime);

        GEngineLoop.Tick();

        if (bLimitFrame)
        {
            do
            {
                Sleep(0);

                QueryPerformanceCounter(&EndTime);

                ElapsedTime = (EndTime.QuadPart - StartTime.QuadPart) * 1000.0 / Frequency.QuadPart;
            } while (ElapsedTime < 1000.0 / TargetFPS);
        }
        else
        {
            QueryPerformanceCounter(&EndTime);
            ElapsedTime = (EndTime.QuadPart - StartTime.QuadPart) * 1000.0 / Frequency.QuadPart;
        }
    }

    return 0;
}

int32 LaunchWindowsStartup(HINSTANCE hInInstance, HINSTANCE hPrevInstance, char*, int32 nCmdShow, const TCHAR* CmdLine)
{
    GEngineLoop.SethInstance(hInInstance);
    int32 ErrorLevel = Main(CmdLine);
    return ErrorLevel;
}


int32 WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int32 nShowCmd)
{
    int32 Result = LaunchWindowsStartup(hInstance, hPrevInstance, lpCmdLine, nShowCmd, nullptr);

    return 0;
}