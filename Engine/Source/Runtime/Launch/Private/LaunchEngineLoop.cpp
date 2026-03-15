#include "LaunchEngineLoop.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Source/Editor/Public/SOutputLog.h"
#include "Engine/Source/Runtime/Core/CoreGlobals.h"
#include "Engine/Source/Runtime/Core/Public/Logging/LogOutputDevice.h"
#include "Engine/StaticMesh.h"
#include "HAL/Platform.h"
#include "Logging/LogMacros.h"
#include "PrimitiveSceneProxy.h"
#include "Runtime/ApplicationCore/Public/Windows/WindowsApplication.h"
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

    Application->SetMessageHandler(GEngine->GetEditorViewport());

    Renderer = new FRendererModule;
    GRenderer = Renderer;
    Renderer->StartupModule((HWND)Application->GetNativeWindowHandle());

    Scene = new FScene();

    /*
        Control Panel
    */
    ControlPanel = new SUIPanel("Jungle Control Panel");
    SpawnHorizontalPanel = new SUIHorizontalPanel("SpawnHorizontalPanel");
    HelloText = new SUIText("");
    FPSText = new SUIText("FPS");
    Separator = new SUISeparator("");
    PrimitiveCombo = new SUICombo("Primitive", {"Sphere", "Cube", "Plane"});
    SpawnButton = new SUIButton("");
    SpawnNumEditText = new SUIEditableText("Number of spawn");
    SceneNameEditText = new SUIEditableText("Scene Name");

    NewSceneButton = new SUIButton("");
    SaveSceneButton = new SUIButton("");
    LoadSceneButton = new SUIButton("");
    OrthogonalCheckbox = new SUICheckbox("Orthogonal");

    FOVEditText = new SUIEditableText("FOV");
    CameraLocHorizontalPanel = new SUIHorizontalPanel("CameraLocHorizontalPanel");
    CameraRotHorizontalPanel = new SUIHorizontalPanel("CameraRotHorizontalPanel");
    CameraLocXEditText = new SUIEditableText("##CameraLocXEditText");
    CameraLocYEditText = new SUIEditableText("##CameraLocYEditText");
    CameraLocZEditText = new SUIEditableText("Camera Location");
    CameraRotXEditText = new SUIEditableText("##CameraRotXEditText");
    CameraRotYEditText = new SUIEditableText("##CameraRotYEditText");
    CameraRotZEditText = new SUIEditableText("Camera Rotation");

    SceneNameEditText->SetSize(300);

    CameraLocHorizontalPanel->AddChild(CameraLocXEditText);
    CameraLocHorizontalPanel->AddChild(CameraLocYEditText);
    CameraLocHorizontalPanel->AddChild(CameraLocZEditText);
    CameraRotHorizontalPanel->AddChild(CameraRotXEditText);
    CameraRotHorizontalPanel->AddChild(CameraRotYEditText);
    CameraRotHorizontalPanel->AddChild(CameraRotZEditText);

    NewSceneButton->SetText("New scene");
    SaveSceneButton->SetText("Save scene");
    LoadSceneButton->SetText("Load scene");

    FPSText->SetText("FPS");

    SpawnButton->SetText("Spawn");
    OnClicked = [this]() { this->FPSText->SetText("Button Clicked"); };
    SpawnButton->OnClicked = OnClicked;

    HelloText->SetText("Hello jungle World!");

    SpawnHorizontalPanel->AddChild(SpawnButton);
    SpawnHorizontalPanel->AddChild(SpawnNumEditText);

    ControlPanel->AddChild(HelloText);
    ControlPanel->AddChild(FPSText);
    ControlPanel->AddChild(Separator);
    ControlPanel->AddChild(PrimitiveCombo);
    ControlPanel->AddChild(SpawnHorizontalPanel);
    ControlPanel->AddChild(Separator);
    ControlPanel->AddChild(SceneNameEditText);
    ControlPanel->AddChild(NewSceneButton);
    ControlPanel->AddChild(SaveSceneButton);
    ControlPanel->AddChild(LoadSceneButton);
    ControlPanel->AddChild(Separator);
    ControlPanel->AddChild(OrthogonalCheckbox);

    ControlPanel->AddChild(FOVEditText);
    ControlPanel->AddChild(CameraLocHorizontalPanel);
    ControlPanel->AddChild(CameraRotHorizontalPanel);

    ControlPanel->SetSize(600, 400);
    SUIManager::Get().RegisterPanel(ControlPanel);

    /*
        Property Window
    */
    PropertyPanel = new SUIPanel("Jungle Property Window");

    TranslationXEditText = new SUIEditableText("##Translation X");
    TranslationYEditText = new SUIEditableText("##Translation Y");
    TranslationZEditText = new SUIEditableText("Translation");
    RotationXEditText = new SUIEditableText("##Rotation X");
    RotationYEditText = new SUIEditableText("##Rotation Y");
    RotationZEditText = new SUIEditableText("Rotation");
    ScaleXEditText = new SUIEditableText("##Scale X");
    ScaleYEditText = new SUIEditableText("##Scale Y");
    ScaleZEditText = new SUIEditableText("Scale");

    TranslationHorizontalPanel = new SUIHorizontalPanel("TranslationHorizontalPanel");
    RotationHorizontalPanel = new SUIHorizontalPanel("RotationHorizontalPanel");
    ScaleHorizontalPanel = new SUIHorizontalPanel("ScaleHorizontalPanel");

    TranslationHorizontalPanel->AddChild(TranslationXEditText);
    TranslationHorizontalPanel->AddChild(TranslationYEditText);
    TranslationHorizontalPanel->AddChild(TranslationZEditText);
    RotationHorizontalPanel->AddChild(RotationXEditText);
    RotationHorizontalPanel->AddChild(RotationYEditText);
    RotationHorizontalPanel->AddChild(RotationZEditText);
    ScaleHorizontalPanel->AddChild(ScaleXEditText);
    ScaleHorizontalPanel->AddChild(ScaleYEditText);
    ScaleHorizontalPanel->AddChild(ScaleZEditText);

    PropertyPanel->AddChild(TranslationHorizontalPanel);
    PropertyPanel->AddChild(RotationHorizontalPanel);
    PropertyPanel->AddChild(ScaleHorizontalPanel);

    PropertyPanel->SetSize(300, 200);
    SUIManager::Get().RegisterPanel(PropertyPanel);

    /*
        Output Log
    */
    SOutputLog *OutputLog = new SOutputLog("Output Log");
    OutputLog->SetSize(1000, 300);
    OutputLog->SetPosition(12, 720);
    SUIManager::Get().RegisterPanel(OutputLog);
    GLog = OutputLog;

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

    HelloText->SetText("Allocation Num: %d, Bytes: %d", GMalloc->MallocStats.CurrentAllocationCount, GMalloc->MallocStats.CurrentAllocationBytes);
}
