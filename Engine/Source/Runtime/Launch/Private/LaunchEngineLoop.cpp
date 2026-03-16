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
#include "Runtime/Core/Public/HAL/MemoryBase.h"
#include "Runtime/Engine/Public/EngineGlobals.h"
#include "Engine/Source/Editor/public/EditorViewport.h"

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

    // TODO: 에디터 측 뷰포트로 수정 필요
    // Application->SetMessageHandler(GEngine->GetEditorViewport());

    Renderer = new FRendererModule;
    GRenderer = Renderer;
    Renderer->StartupModule((HWND)Application->GetNativeWindowHandle());

    Scene = new FScene();
    LevelEditor = new FLevelEditor();
    LevelEditor->Init();

    UE_LOG(LogTemp, Log, "Hello Jungle %d! This is Log Verbosity", 2026);
    UE_LOG(LogTemp, Warning, "Hello Jungle %d! This is Warning Verbosity", 2026);
    UE_LOG(LogTemp, Error, "Hello Jungle %d! This is Error Verbosity", 2026);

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

    Renderer->BeginRendering(Scene);

    LevelEditor->Tick();
}
