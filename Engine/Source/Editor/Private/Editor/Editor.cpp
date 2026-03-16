#include "Editor/Editor.h"
#include "Editor/ControlPanel.h"
#include "Editor/PropertyPanel.h"
#include "Editor/EditorViewport.h"
#include "EditorViewportClient.h"
#include "EngineGlobals.h"
#include "OutputLog.h"
#include <Runtime/Core/CoreGlobals.h>
#include <UIManager.h>

void FEditor::Init()
{
    EditorViewport = new FEditorViewport;
    FEditorViewportClient* ViewportClient = new FEditorViewportClient();
    
    EditorViewport->SetEditorViewportClient(ViewportClient);
    ViewportClient->SetScreenView(GSceneView);

    FEditorViewportClient *ViewportClient = new FEditorViewportClient();
    ViewportClient->SetWorld(&GEngine->GetWorld());
    EditorViewport->SetEditorViewportClient(ViewportClient);

    ControlPanel = new SControlPanel("Jungle Control Panel");
    ControlPanel->SetViewportClient(ViewportClient);
    ControlPanel->SetSize(530, 330);
    ControlPanel->SetPosition(7, 7);

    PropertyPanel = new SPropertyPanel("Jungle Property Window");
    PropertyPanel->SetViewportClient(ViewportClient);
    PropertyPanel->SetPosition(636, 7);
    PropertyPanel->SetSize(300, 200);

    OutputLog = new SOutputLog("Jungle Console Log");
    OutputLog->SetSize(1000, 300);
    OutputLog->SetPosition(12, 720);

    SUIManager::Get().RegisterPanel(ControlPanel);
    SUIManager::Get().RegisterPanel(PropertyPanel);
    SUIManager::Get().RegisterPanel(OutputLog);

    GLog = OutputLog;
}

void FEditor::Tick(float deltaTime, int32 Width, int32 Height)
{
    if (EditorViewport && EditorViewport->GetEditorViewportClient())
    {
        FEditorViewportClient* Client = EditorViewport->GetEditorViewportClient();
        Client->Update(deltaTime);
        Client->Draw(static_cast<float>(Width), static_cast<float>(Height));
    }
}

void FEditor::Exit()
{
    SUIManager::Get().UnregisterPanel(ControlPanel);
    SUIManager::Get().UnregisterPanel(PropertyPanel);
    SUIManager::Get().UnregisterPanel(OutputLog);

    delete ControlPanel;
    delete PropertyPanel;
    delete OutputLog;

    if (EditorViewport != nullptr)
    {
        delete EditorViewport->GetEditorViewportClient();
        delete EditorViewport;
    }

    ControlPanel = nullptr;
    PropertyPanel = nullptr;
    OutputLog = nullptr;
    EditorViewport = nullptr;
}

FEditorViewport *FEditor::GetEditorViewport() { return EditorViewport; }

FEditorViewportClient *FEditor::GetEditorViewportClient()
{
    return EditorViewport ? EditorViewport->GetEditorViewportClient() : nullptr;
}
