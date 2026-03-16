#pragma once
#include "Runtime\Core\Public\HAL\Platform.h"
class SControlPanel;
class SPropertyPanel;
class SOutputLog;
class FEditorViewport;
class FEditorViewportClient;

class FEditor
{
  public:
    void Init();
    void Tick(float deltaTime, int32 Width, int32 Height);
    void Exit();

    FEditorViewport       *GetEditorViewport();
    FEditorViewportClient *GetEditorViewportClient();

  private:
    SControlPanel  *ControlPanel = nullptr;
    SPropertyPanel *PropertyPanel = nullptr;
    SOutputLog     *OutputLog = nullptr;

    FEditorViewport       *EditorViewport = nullptr;
};
