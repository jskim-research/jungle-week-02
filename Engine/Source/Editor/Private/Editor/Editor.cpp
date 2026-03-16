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
    FEditorViewportClient* ViewportClient = new FEditorViewportClient();
    
    EditorViewport->SetEditorViewportClient(ViewportClient);
    ViewportClient->SetScreenView(GSceneView);

    ControlPanel = new SControlPanel("Jungle Control Panel");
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
}

void FEditor::Tick(float deltaTime)
{
    if (EditorViewport && EditorViewport->GetEditorViewportClient())
    {
        FEditorViewportClient* Client = EditorViewport->GetEditorViewportClient();
        Client->Update(deltaTime);
        Client->Draw(1024.0f, 1024.0f); // 윈도우 크기는 나중에 동적으로 가져오도록 개선 필요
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
    
    if (EditorViewport)
    {
        // ViewportClient는 EditorViewport가 소유하고 관리한다고 가정하거나 
        // 여기서 명시적으로 지워줘야 합니다.
        delete EditorViewport->GetEditorViewportClient();
        delete EditorViewport;
    }

    ControlPanel = nullptr;
    PropertyPanel = nullptr;
    OutputLog = nullptr;
    EditorViewport = nullptr;
}

FEditorViewport *FEditor::GetEditorViewport() 
{
    return EditorViewport;
}

FEditorViewportClient *FEditor::GetEditorViewportClient() 
{
    return EditorViewport ? EditorViewport->GetEditorViewportClient() : nullptr;
}
