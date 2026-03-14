#include "Engine/Source/Runtime/Launch/Public/LaunchEngineLoop.h"
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Source/Runtime/Engine/Public/PrimitiveSceneProxy.h"
#include "Engine/Source/Runtime/Engine/Public/StaticMeshSceneProxy.h"

FEngineLoop::FEngineLoop()
{ }

int32 FEngineLoop::PreInit(const TCHAR* CmdLine)
{
    return 0;
}

int32 FEngineLoop::Init()
{ 
    Scene = new FScene();
    
    Renderer.StartupModule(hInstance);

    return 0;
}

void FEngineLoop::Exit()
{ 
    Renderer.ShutdownModule();
}

void FEngineLoop::Tick() 
{ Renderer.BeginRendering(Scene); }
