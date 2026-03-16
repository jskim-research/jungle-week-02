#include "LaunchEngineLoop.h"
#include "Components/StaticMeshComponent.h"
#include "Runtime/Core/CoreGlobals.h"
#include "Engine/Source/Runtime/Core/Public/Logging/LogOutputDevice.h"
#include "Engine/StaticMesh.h"
#include "EngineGlobals.h"
#include "HAL/Platform.h"
#include "Logging/LogMacros.h"
#include "PrimitiveSceneProxy.h"
#include "Runtime/ApplicationCore/Public/Windows/WindowsApplication.h"
#include "Runtime/Core/Public/HAL/MemoryBase.h"
#include "Scene.h"
#include "StaticMeshSceneProxy.h""
#include "Engine/Source/Editor/public/EditorViewport.h"
#include "Editor/Editor.h"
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

    GetRenderer()->StartupModule((HWND)Application->GetNativeWindowHandle());
    GEngine->GetWorld().SetScene(GetRenderer()->GetScene());

    Editor = new FEditor();
    Editor->Init();

    // LevelEditor가 소유한 viewport / viewport client 를 애플리케이션 입력 체인에 연결
    FEditorViewport*       EditorViewport = Editor->GetEditorViewport();
    FEditorViewportClient *EditorViewportClient = Editor->GetEditorViewportClient();

    // 현재 편집 중인 월드를 viewport client 에 연결
    EditorViewportClient->SetWorld(&GEngine->GetWorld());

    // 플랫폼 애플리케이션이 바로 editor viewport 를 message handler 로 호출
    Application->SetMessageHandler(EditorViewport);

    UE_LOG(LogTemp, Log, "Hello Jungle %d! This is Log Verbosity", 2026);
    UE_LOG(LogTemp, Warning, "Hello Jungle %d! This is Warning Verbosity", 2026);
    UE_LOG(LogTemp, Error, "Hello Jungle %d! This is Error Verbosity", 2026);

    // 테스트용 큐브 생성
    GTestCube = new UStaticMesh;
    GTestCube->RenderData = new FStaticMeshRenderData;
    GTestCube->RenderData->VertexBuffer = GetRenderer()->GetTestVertexBuffer();
    GTestCube->RenderData->VertexNum = GetRenderer()->GetTestVertexNum();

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
    if (Application != nullptr)
    {
        Application->SetMessageHandler(nullptr);
        Application->DestroyApplicationWindow();
    }

    Editor->Exit();

    delete Editor;
    Editor = nullptr;

    delete GSceneView;
    GSceneView = nullptr;

    delete GEngine;
    GEngine = nullptr;
}

void FEngineLoop::Tick()
{
    Application->PumpMessages();

    GEngine->Tick(GetDeltaTime());

    if (Editor != nullptr)
    {
        const FWindowsWindow& Window = static_cast<FWindowsApplication*>(Application)->GetWindow();
        Editor->Tick(GetDeltaTime(), Window.GetWidth(), Window.GetHeight());
    }

    if (GetRenderer() != nullptr && GetRenderer()->GetScene() != nullptr)
    {
        GetRenderer()->BeginRendering();
    }
}