#include "LaunchEngineLoop.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Runtime/SlateCore/Public/UIManager.h"
#include "Runtime/Slate/Public/UIPanel.h"
#include "Runtime/Slate/Public/Widgets/UIText.h"
#include "Runtime/Slate/Public/Widgets/UISeparator.h"
#include "Runtime/Slate/Public/Widgets/UICombo.h"
#include "Runtime/Slate/Public/Widgets/UIButton.h"
#include "Runtime/Slate/Public/Widgets/UIEditableText.h"
#include "Runtime/Slate/Public/Widgets/UICheckbox.h"
#include "Runtime/Slate/Public/UIHorizontalPanel.h"
#include "HAL/Platform.h"
#include "PrimitiveSceneProxy.h"
#include "Scene.h"
#include "StaticMeshSceneProxy.h"
#include "Runtime/ApplicationCore/Public/Windows/WindowsApplication.h"
#include "Engine/Source/Runtime/Core/CoreGlobals.h"
#include "Runtime/Core/Public/HAL/MemoryBase.h"

FEngineLoop::FEngineLoop() {}

int32 FEngineLoop::PreInit(const TCHAR *CmdLine) { return 0; }

int32 FEngineLoop::Init()
{ 
    bool bResult;

    Application = FWindowsApplication::Create();
    bResult = Application->CreateApplicationWindow(L"Test", 1024, 1024);
    if (!bResult)
        return 1;

    Application->ShowWindow();

    Renderer = new FRendererModule;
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
    OnClicked = [this]() { this->FPSText->SetText("Button Clicked");};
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
        Console Panel
    */
    ConsolePanel = new SUIPanel("Console");
    ConsoleDescText = new SUIText("ConsoleDescText");
    ConsoleDescHelpText = new SUIText("ConsoleDescHelpText");
    AddDebugTextButton = new SUIButton("AddDebugTestButton");
    AddDebugErrorButton = new SUIButton("AddDebugErrorButton");
    ClearButton = new SUIButton("ClearButton");
    CopyButton = new SUIButton("CopyButton");
    OptionsButton = new SUIButton("OptionsButton");
    OptionsText = new SUIEditableText("OptionsText");
    ConsoleBelowText = new SUIText("ConsoleBelowText");
    ConsolePanel_AboveButtons = new SUIHorizontalPanel("ConsolePanel_AboveButtons");

    ConsoleDescText->SetText("This is our Console");

    ConsolePanel_AboveButtons->AddChild(AddDebugTextButton);
    ConsolePanel_AboveButtons->AddChild(AddDebugErrorButton);
    ConsolePanel_AboveButtons->AddChild(ClearButton);
    ConsolePanel_AboveButtons->AddChild(CopyButton);

    ConsolePanel->AddChild(ConsoleDescText);
    ConsolePanel->AddChild(ConsoleDescHelpText);
    ConsolePanel->AddChild(ConsolePanel_AboveButtons);
    ConsolePanel->AddChild(Separator);
    ConsolePanel->AddChild(OptionsButton);
    ConsolePanel->AddChild(OptionsText);
    ConsolePanel->AddChild(ConsoleBelowText);
    ConsolePanel->AddChild(Separator);

    ConsolePanel->SetSize(1000, 300);
    SUIManager::Get().RegisterPanel(ConsolePanel);

    return 0;
}

void FEngineLoop::Exit()
{
    Application->DestroyApplicationWindow();
}

void FEngineLoop::Tick()
{
    Application->PumpMessages();
    Renderer->BeginRendering(Scene);

    HelloText->SetText("Allocation Num: %d, Bytes: %d", GMalloc->MallocStats.CurrentAllocationCount, GMalloc->MallocStats.CurrentAllocationBytes);
}
