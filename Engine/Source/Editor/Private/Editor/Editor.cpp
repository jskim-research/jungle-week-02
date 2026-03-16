#include "Editor/Editor.h"
#include "Editor/ControlPanel.h"
#include "Editor/PropertyPanel.h"
#include "EditorViewport.h"
#include "EditorViewportClient.h"
#include "EngineGlobals.h"
#include "OutputLog.h"
#include <Runtime/Core/CoreGlobals.h>
#include <UIManager.h>
#include "Runtime/Engine/Public/EngineGlobals.h"

void FEditor::Init()
{
    EditorViewport = new FEditorViewport;
    /*EditorViewport->SetWorld(&GEngine->GetWorld());
    EditorViewport->GetViewportClient()->SetScreenView(GSceneView);*/
    EditorViewport->SetEditorViewportClient(new FEditorViewportClient);

    ControlPanel = new SControlPanel("Jungle Control Panel");
    //ControlPanel->SetViewportClient(GetEditorViewportClient());
    ControlPanel->SetSize(530, 330);
    ControlPanel->SetPosition(7, 7);

    PropertyPanel = new SPropertyPanel("Jungle Property Window");
    PropertyPanel->SetPosition(636, 7);
    PropertyPanel->SetSize(300, 200);

    OutputLog = new SOutputLog("Jungle Console Log");
    OutputLog->SetSize(1000, 300);
    OutputLog->SetPosition(12, 720);

    SUIManager::Get().RegisterPanel(ControlPanel);
    SUIManager::Get().RegisterPanel(PropertyPanel);
    SUIManager::Get().RegisterPanel(OutputLog);

    GLog = OutputLog;

    EditorViewport.SetViewportClient(&EditorViewportClient);
    EditorViewportClient.SetScreenView(GSceneView);
}

void FEditor::Tick(float deltaTime)
{
    /*if (EditorViewport)
    {
        EditorViewport->Tick(deltaTime);
    }*/
}

void FEditor::Exit()
{
    SUIManager::Get().UnregisterPanel(ControlPanel);
    SUIManager::Get().UnregisterPanel(PropertyPanel);
    SUIManager::Get().UnregisterPanel(OutputLog);

    delete ControlPanel;
    delete PropertyPanel;
    delete OutputLog;
    //delete EditorViewport;

    ControlPanel = nullptr;
    PropertyPanel = nullptr;
    OutputLog = nullptr;
    //EditorViewport = nullptr;
}

FEditorViewport *FEditor::GetEditorViewport() 
{
    return EditorViewport;
}

FEditorViewportClient *FEditor::GetEditorViewportClient() 
{
    return EditorViewport->GetEditorViewportClient();
}
