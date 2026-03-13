#include "Engine/Source/Runtime/Launch/Public/LaunchEngineLoop.h"
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"

FEngineLoop::FEngineLoop()
{ }

int32 FEngineLoop::PreInit(const TCHAR* CmdLine)
{
    return 0;
}

int32 FEngineLoop::Init()
{ 
    Renderer.StartupModule(hInstance);
    return 0;
}

void FEngineLoop::Exit()
{ 
    Renderer.ShutdownModule();
    bIsExit = true; 
}

void FEngineLoop::Tick() 
{ Renderer.BeginRendering(); }
