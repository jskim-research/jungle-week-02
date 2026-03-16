#include "LaunchEngineLoop.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Source/Editor/Public/OutputLog.h"
#include "Engine/Source/Runtime/Core/CoreGlobals.h"
#include "Engine/Source/Runtime/Core/Public/Logging/LogOutputDevice.h"
#include "Engine/StaticMesh.h"
#include "HAL/Platform.h"
#include "LevelEditor/LevelEditor.h"
#include "Logging/LogMacros.h"
#include "PrimitiveSceneProxy.h"
#include "Runtime/ApplicationCore/Public/Windows/WindowsApplication.h"
#include "Runtime/Core/Public/HAL/MemoryBase.h"
#include "Runtime/Engine/Public/EngineGlobals.h"
#include "Runtime/Slate/Public/UIHorizontalPanel.h"
#include "Runtime/Slate/Public/UIPanel.h"
#include "Runtime/Slate/Public/Widgets/UIButton.h"
#include "Runtime/Slate/Public/Widgets/UICheckbox.h"
#include "Runtime/Slate/Public/Widgets/UICombo.h"
#include "Runtime/Slate/Public/Widgets/UIEditableText.h"
#include "Runtime/Slate/Public/Widgets/UISeparator.h"
#include "Runtime/Slate/Public/Widgets/UIText.h"
#include "Runtime/SlateCore/Public/UIManager.h"
#include "Scene.h"
#include "StaticMeshSceneProxy.h"
#include "Engine/Source/Editor/public/EditorViewport.h"
#include "Runtime/Engine/Public/Engine/World.h"
#include "Runtime/Engine/Public/GameFramework/Actor.h"


FEngineLoop::FEngineLoop() {}

int32 FEngineLoop::PreInit(const TCHAR *CmdLine) 
{ 
    GEngine = new FEngine;
    GSceneView = new FSceneView;
    return 0; 
}

int32 FEngineLoop::Init()
{
    bool bResult;

    Application = FWindowsApplication::Create();
    bResult = Application->CreateApplicationWindow(L"Test", 1024, 1024);
    if (!bResult)
        return 1;

    Application->ShowWindow();
    
    GEngine->Init();

    Application->SetMessageHandler(GEngine->GetEditorViewport());

    Renderer = new FRendererModule;
    GRenderer = Renderer;
    Renderer->StartupModule((HWND)Application->GetNativeWindowHandle());

    GEngine->GetWorld().SetScene(new FScene);
    LevelEditor = new FLevelEditor();
    LevelEditor->Init();

    UE_LOG(LogTemp, Log, "Hello Jungle %d! This is Log Verbosity", 2026);
    UE_LOG(LogTemp, Warning, "Hello Jungle %d! This is Warning Verbosity", 2026);
    UE_LOG(LogTemp, Error, "Hello Jungle %d! This is Error Verbosity", 2026);

    // 테스트용 큐브 생성
    GTestCube = new UStaticMesh;
    GTestCube->RenderData = new FStaticMeshRenderData;
    GTestCube->RenderData->VertexBuffer = Renderer->GetTestVertexBuffer();
    GTestCube->RenderData->VertexNum = Renderer->GetTestVertexNum();

    FVector V1(10, 0, 0);
    GEngine->GetWorld().SpawnActor(AActor::StaticClass(), &V1);
    
    FVector V2(-10, 0, 0);
    GEngine->GetWorld().SpawnActor(AActor::StaticClass(), &V2);

    FVector V3(-30, 30, 0);
    GEngine->GetWorld().SpawnActor(AActor::StaticClass(), &V3);

    return 0;
}

void FEngineLoop::Exit() 
{ 
    Application->DestroyApplicationWindow(); 
    delete GSceneView;
    GSceneView = nullptr;
}

void FEngineLoop::Tick()
{
    // Platform Message 처리 (우선 실행 필요)
    Application->PumpMessages();

    GEngine->Tick(GetDeltaTime());

    Renderer->BeginRendering(GEngine->GetWorld().GetScene());

    LevelEditor->Tick();
}
