#include "LevelEditor/PropertyPanel.h"
#include "Widgets/UIEditableText.h"
#include "UIHorizontalPanel.h"
#include <imgui.h>

SPropertyPanel::SPropertyPanel(FString name) : SUIPanel(std::move(name)) 
{
    /*TranslationXEditText = new SUIEditableText("##Translation X");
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

    AddChild(TranslationHorizontalPanel);
    AddChild(RotationHorizontalPanel);
    AddChild(ScaleHorizontalPanel);

    SetSize(300, 200);*/
}

SPropertyPanel::~SPropertyPanel() {}

void SPropertyPanel::Render() 
{

}

void SPropertyPanel::Update(float deltaTime) 
{

}
