#include "Engine/Source/Runtime/Launch/Public/LaunchEngineLoop.h"
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Source/Runtime/Engine/Public/PrimitiveSceneProxy.h"
#include "Engine/Source/Runtime/Engine/Public/StaticMeshSceneProxy.h"
#include "Runtime/SlateCore/Public/UIManager.h"
#include "Runtime/Slate/Public/UIPanel.h"
#include "Runtime/Slate/Public/Widgets/UIText.h"
#include "Runtime/Slate/Public/Widgets/UISeparator.h"
#include "Runtime/Slate/Public/Widgets/UICombo.h"
#include "Runtime/Slate/Public/Widgets/UIButton.h"
#include "Runtime/Slate/Public/Widgets/UIEditableText.h"
#include "Runtime/Slate/Public/Widgets/UICheckbox.h"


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

    /*
        Control Panel
    */
    ControlPanel = new SUIPanel("Jungle Control Panel");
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

    CameraLocXEditText = new SUIEditableText("Camera Location X");
    CameraLocYEditText = new SUIEditableText("Camera Location Y");
    CameraLocZEditText = new SUIEditableText("Camera Location Z");
    CameraRotXEditText = new SUIEditableText("Camera Rotation X");
    CameraRotYEditText = new SUIEditableText("Camera Rotation Y");
    CameraRotZEditText = new SUIEditableText("Camera Rotation Z");

    NewSceneButton->SetText("New scene");
    SaveSceneButton->SetText("Save scene");
    LoadSceneButton->SetText("Load scene");

    FPSText->SetText("FPS");

    SpawnButton->SetText("Spawn");
    OnClicked = [this]() { this->FPSText->SetText("Button Clicked");};
    SpawnButton->OnClicked = OnClicked;
    
    HelloText->SetText("Hello jungle World!");

    ControlPanel->AddChild(HelloText);
    ControlPanel->AddChild(FPSText);
    ControlPanel->AddChild(Separator);
    ControlPanel->AddChild(PrimitiveCombo);
    ControlPanel->AddChild(SpawnButton);
    ControlPanel->AddChild(SpawnNumEditText);
    ControlPanel->AddChild(Separator);
    ControlPanel->AddChild(SceneNameEditText);
    ControlPanel->AddChild(NewSceneButton);
    ControlPanel->AddChild(SaveSceneButton);
    ControlPanel->AddChild(LoadSceneButton);
    ControlPanel->AddChild(Separator);
    ControlPanel->AddChild(OrthogonalCheckbox);

    ControlPanel->AddChild(CameraLocXEditText);
    ControlPanel->AddChild(CameraLocYEditText);
    ControlPanel->AddChild(CameraLocZEditText);
    ControlPanel->AddChild(CameraRotXEditText);
    ControlPanel->AddChild(CameraRotYEditText);
    ControlPanel->AddChild(CameraRotZEditText);
    
    ControlPanel->SetSize(600, 600);
    SUIManager::Get().RegisterPanel(ControlPanel);

    /*
        Property Window    
    */
    PropertyPanel = new SUIPanel("Jungle Property Window");

    TranslationXEditText = new SUIEditableText("Translation X");
    TranslationYEditText = new SUIEditableText("Translation Y");
    TranslationZEditText = new SUIEditableText("Translation Z");
    RotationXEditText = new SUIEditableText("Rotation X");
    RotationYEditText = new SUIEditableText("Rotation Y");
    RotationZEditText = new SUIEditableText("Rotation Z");
    ScaleXEditText = new SUIEditableText("Scale X");
    ScaleYEditText = new SUIEditableText("Scale Y");
    ScaleZEditText = new SUIEditableText("Scale Z");

    PropertyPanel->AddChild(TranslationXEditText);
    PropertyPanel->AddChild(TranslationYEditText);
    PropertyPanel->AddChild(TranslationZEditText);
    PropertyPanel->AddChild(RotationXEditText);
    PropertyPanel->AddChild(RotationYEditText);
    PropertyPanel->AddChild(RotationZEditText);
    PropertyPanel->AddChild(ScaleXEditText);
    PropertyPanel->AddChild(ScaleYEditText);
    PropertyPanel->AddChild(ScaleZEditText);

    PropertyPanel->SetSize(500, 300);
    SUIManager::Get().RegisterPanel(PropertyPanel);

    /*
        Console Panel
    */
    ConsolePanel = new SUIPanel("Console");
    ConsoleDescText = new SUIText("ConsoleDescText");
    ConsoleDescHelpText = new SUIText("ConsoleDescHelpText");
    AddDebugTestButton = new SUIButton("AddDebugTestButton");
    AddDebugErrorButton = new SUIButton("AddDebugErrorButton");
    ClearButton = new SUIButton("ClearButton");
    CopyButton = new SUIButton("CopyButton");
    OptionsButton = new SUIButton("OptionsButton");
    OptionsText = new SUIEditableText("OptionsText");
    ConsoleBelowText = new SUIText("ConsoleBelowText");

    ConsolePanel->AddChild(ConsoleDescText);
    ConsolePanel->AddChild(ConsoleDescHelpText);
    ConsolePanel->AddChild(AddDebugTestButton);
    ConsolePanel->AddChild(AddDebugErrorButton);
    ConsolePanel->AddChild(ClearButton);
    ConsolePanel->AddChild(CopyButton);
    ConsolePanel->AddChild(OptionsButton);
    ConsolePanel->AddChild(OptionsText);
    ConsolePanel->AddChild(ConsoleBelowText);

    ConsolePanel->SetSize(1000, 300);
    SUIManager::Get().RegisterPanel(ConsolePanel);
    return 0;
}

void FEngineLoop::Exit()
{ 
    Renderer.ShutdownModule();
}

void FEngineLoop::Tick() 
{ Renderer.BeginRendering(Scene); }
