#include "Engine/Source/Runtime/Launch/Public/LaunchEngineLoop.h"
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"
#include "Components/UStaticMeshComponent.h"
#include "Engine/UStaticMesh.h"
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

    for (int i = 0; i < 3; i++)
    {
        UStaticMeshComponent *StaticMeshComp = new UStaticMeshComponent();
        StaticMeshComp->SetStaticMesh(new UStaticMesh);
        StaticMeshComp->GetStaticMesh()->Initialize();
        StaticMeshComp->GetStaticMesh()->RenderData->SetVertexBuffer(
            Renderer.CreateTriangleBuffer());

        FStaticMeshSceneProxy *Proxy = new FStaticMeshSceneProxy;
        Proxy->RenderData = StaticMeshComp->GetStaticMesh()->RenderData;
        Scene->AddPrimitive(Proxy);
    }
    return 0;
}

void FEngineLoop::Exit()
{ 
    Renderer.ShutdownModule();
}

void FEngineLoop::Tick() 
{ Renderer.BeginRendering(Scene); }
