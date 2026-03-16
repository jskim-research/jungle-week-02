#pragma once

#include "EditorViewport.h"
#include "EditorViewportClient.h"

class SControlPanel;
class SPropertyPanel;
class SOutputLog;

class FLevelEditor
{
  public:
    void Init();
    void Tick(float DeltaTime);
    void Exit();

    FEditorViewport       &GetEditorViewport() { return EditorViewport; }
    const FEditorViewport &GetEditorViewport() const { return EditorViewport; }

    FEditorViewportClient       &GetEditorViewportClient() { return EditorViewportClient; }
    const FEditorViewportClient &GetEditorViewportClient() const { return EditorViewportClient; }

  private:
    SControlPanel  *ControlPanel = nullptr;
    SPropertyPanel *PropertyPanel = nullptr;
    SOutputLog     *OutputLog = nullptr;

    FEditorViewport       EditorViewport;
    FEditorViewportClient EditorViewportClient;
};