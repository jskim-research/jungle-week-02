#include "LevelEditor/LevelEditor.h"
#include "LevelEditor/ControlPanel.h"
#include "LevelEditor/PropertyPanel.h"
#include "OutputLog.h"
#include <Runtime/Core/CoreGlobals.h>
#include <UIManager.h>
#include "Runtime/Engine/Public/EngineGlobals.h"

void FLevelEditor::Init()
{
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

    EditorViewport.SetViewportClient(&EditorViewportClient);
    EditorViewportClient.SetScreenView(GSceneView);
}

void FLevelEditor::Tick(float DeltaTime)
{
    EditorViewportClient.Update(DeltaTime);
    
    //TODO
    EditorViewportClient.Draw(1024.0f, 1024.0f);
}

void FLevelEditor::Exit()
{
    SUIManager::Get().UnregisterPanel(ControlPanel);
    SUIManager::Get().UnregisterPanel(PropertyPanel);
    SUIManager::Get().UnregisterPanel(OutputLog);

    delete ControlPanel;
    delete PropertyPanel;
    delete OutputLog;

    ControlPanel = nullptr;
    PropertyPanel = nullptr;
    OutputLog = nullptr;
}