#include "LaunchEngineLoop.h"
#include "Components/StaticMeshComponent.h"
#include "Editor/Editor.h"
#include "Engine/Source/Editor/public/EditorViewport.h"
#include "Engine/Source/Runtime/Core/Public/Logging/LogOutputDevice.h"
#include "Engine/StaticMesh.h"
#include "EngineGlobals.h"
#include "HAL/Platform.h"
#include "Logging/LogMacros.h"
#include "PrimitiveSceneProxy.h"
#include "Runtime/ApplicationCore/Public/Windows/WindowsApplication.h"
#include "Runtime/Core/CoreGlobals.h"
#include "Runtime/Core/Public/HAL/MemoryBase.h"
#include "Scene.h"
#include "StaticMeshSceneProxy.h"
#include "Windows/WindowsApplication.h"
#include "UIManager.h"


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

    bResult = Application->CreateApplicationWindow(L"Jungle Techlab Week2", 1024, 1024);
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

    // LevelEditor가 소유한 viewport / viewport client를 애플리케이션 입력 체인에 연결
    FEditorViewport       *EditorViewport = Editor->GetEditorViewport();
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
    GTestCube->RenderData->VertexBuffer = GetRenderer()->CreateVertexBuffer(cube_vertices, sizeof(cube_vertices));
    GTestCube->RenderData->VertexNum = sizeof(cube_vertices) / sizeof(cube_vertices[0]);

    FStaticMeshBuildVertex PlaneVertices[3] = {
        {0.f, -1.f, -0.5f, 1, 0, 0, 1}, // 좌하
        {0.0f, 1.f, -0.5f, 0, 1, 0, 1}, // 상
        {-1.f, -1.f, -0.5f, 0, 0, 1, 1} // 우하
    };

    GTestPlane = new UStaticMesh;
    GTestPlane->RenderData = new FStaticMeshRenderData;
    GTestPlane->RenderData->VertexBuffer =
        GetRenderer()->CreateVertexBuffer(PlaneVertices, sizeof(PlaneVertices));
    GTestPlane->RenderData->VertexNum = sizeof(PlaneVertices) / sizeof(PlaneVertices[0]);

    GTestSphere = new UStaticMesh;
    GTestSphere->RenderData = new FStaticMeshRenderData;
    GTestSphere->RenderData->VertexBuffer = GetRenderer()->CreateVertexBuffer(sphere_vertices, sizeof(sphere_vertices));
    GTestSphere->RenderData->VertexNum = sizeof(sphere_vertices) / sizeof(sphere_vertices[0]);

    FVector V1(10, 0, 0);

    AActor *Actor;
    Actor = GEngine->GetWorld().SpawnActor(AActor::StaticClass(), &V1);
    Actor->SetRootComponent(new UCubeComp);
    
    FVector V2(-10, 0, 0);
    Actor = GEngine->GetWorld().SpawnActor(AActor::StaticClass(), &V2);
    Actor->SetRootComponent(new USphereComp);

    FVector V3(-30, 30, 0);
    Actor = GEngine->GetWorld().SpawnActor(AActor::StaticClass(), &V3);
    Actor->SetRootComponent(new UPlaneComp);

    
    FVector V4(-50, 30, 0);
    Actor = GEngine->GetWorld().SpawnActor(AActor::StaticClass(), &V4);
    Actor->SetRootComponent(new UPlaneComp);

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

    const float DeltaTime = GetDeltaTime();

    GEngine->Tick(DeltaTime);

    if (Editor != nullptr)
    {
        Editor->Tick(DeltaTime);
    }

    if (Renderer != nullptr && Editor != nullptr)
    {
        FEditorViewportClient *Client = Editor->GetEditorViewportClient();
        if (Client != nullptr)
        {
            const int32 Width = Application->GetWindowWidth();
            const int32 Height = Application->GetWindowHeight();

            FEditorComputedView Computed = FEditorViewportClient::BuildComputedView(
                Client->GetCameraTransform(), Client->GetViewState(), static_cast<float>(Width),
                static_cast<float>(Height));

            FSceneView SceneView;
            SceneView.SetComputedView(Computed);

            Renderer->BeginFrame();
            Renderer->RenderFrame(&SceneView);
            Renderer->EndFrame();
        }
    }
}