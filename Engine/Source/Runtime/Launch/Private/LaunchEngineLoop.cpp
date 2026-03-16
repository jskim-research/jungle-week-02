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
#include "EditorViewport.h"
#include "EditorViewportClient.h"

FEngineLoop::FEngineLoop() {}

int32 FEngineLoop::PreInit(const TCHAR *CmdLine)
{
    GEngine = new FEngine;
    GSceneView = new FSceneView;
    return 0;
}

int32 FEngineLoop::Init()
{
    bool bResult = false;

    Application = FWindowsApplication::Create();
    if (Application == nullptr)
    {
        return 1;
    }

    bResult = Application->CreateApplicationWindow(L"Test", 1024, 1024);
    if (!bResult)
    {
        return 1;
    }

    Application->ShowWindow();

    GEngine->Init();

    Renderer = new FRendererModule;
    GRenderer = Renderer;
    Renderer->StartupModule((HWND)Application->GetNativeWindowHandle());

    Scene = new FScene();

    LevelEditor = new FLevelEditor();
    LevelEditor->Init();

    // LevelEditor가 소유한 viewport / viewport client를 애플리케이션 입력 체인에 연결
    FEditorViewport& EditorViewport = LevelEditor->GetEditorViewport();
    FEditorViewportClient& EditorViewportClient = LevelEditor->GetEditorViewportClient();

    // 현재 편집 중인 월드를 viewport client에 연결
    EditorViewportClient.SetWorld(&GEngine->GetWorld());

    // 플랫폼 애플리케이션이 바로 editor viewport를 message handler로 호출
    Application->SetMessageHandler(&EditorViewport);

    UE_LOG(LogTemp, Log, "Hello Jungle %d! This is Log Verbosity", 2026);
    UE_LOG(LogTemp, Warning, "Hello Jungle %d! This is Warning Verbosity", 2026);
    UE_LOG(LogTemp, Error, "Hello Jungle %d! This is Error Verbosity", 2026);

    return 0;
}

void FEngineLoop::Exit()
{
    if (Application != nullptr)
    {
        Application->SetMessageHandler(nullptr);
        Application->DestroyApplicationWindow();
    }

    delete LevelEditor;
    LevelEditor = nullptr;

    delete Scene;
    Scene = nullptr;

    delete Renderer;
    Renderer = nullptr;
    GRenderer = nullptr;

    delete GSceneView;
    GSceneView = nullptr;

    delete GEngine;
    GEngine = nullptr;
}

void FEngineLoop::Tick()
{
    Application->PumpMessages();

    GEngine->Tick(GetDeltaTime());

    if (LevelEditor != nullptr)
    {
        LevelEditor->Tick();
    }

    if (Renderer != nullptr && Scene != nullptr)
    {
        Renderer->BeginRendering(Scene);
    }
}