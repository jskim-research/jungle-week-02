#include "LevelEditor/ControlPanel.h"
#include "UIHorizontalPanel.h"
#include "Widgets/UIText.h"
#include "Widgets/UISeparator.h"
#include "Widgets/UICombo.h"
#include "Widgets/UIButton.h"
#include "Widgets/UIEditableText.h"
#include "Widgets/UICheckbox.h"
#include <Runtime/Core/CoreGlobals.h>

SControlPanel::SControlPanel(FString name) : SUIPanel(std::move(name)) 
{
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

    AddChild(HelloText);
    AddChild(FPSText);
    AddChild(Separator);
    AddChild(PrimitiveCombo);
    AddChild(SpawnHorizontalPanel);
    AddChild(Separator);
    AddChild(SceneNameEditText);
    AddChild(NewSceneButton);
    AddChild(SaveSceneButton);
    AddChild(LoadSceneButton);
    AddChild(Separator);
    AddChild(OrthogonalCheckbox);

    AddChild(FOVEditText);
    AddChild(CameraLocHorizontalPanel);
    AddChild(CameraRotHorizontalPanel);

    SetSize(600, 400);
}

SControlPanel::~SControlPanel() 
{}

void SControlPanel::Update(float deltaTime) {}
