#include "LevelEditor/LevelEditor.h"
#include "LevelEditor/ControlPanel.h"
#include "LevelEditor/PropertyPanel.h"
#include "OutputLog.h"
#include <Runtime/Core/CoreGlobals.h>
#include <UIManager.h>

void FLevelEditor::Init()
{
    EditorViewport.SetViewportClient(&EditorViewportClient);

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

void FLevelEditor::Tick()
{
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