#pragma once

class SControlPanel;
class SPropertyPanel;
class SOutputLog;
class FEditorViewport;

class FEditor
{
  public:
    void Init();
    void Tick(float deltaTime);
    void Exit();

    FEditorViewport       *GetEditorViewport();
    const FEditorViewport *GetEditorViewport() const;

  private:
    SControlPanel  *ControlPanel = nullptr;
    SPropertyPanel *PropertyPanel = nullptr;
    SOutputLog     *OutputLog = nullptr;

    FEditorViewport *EditorViewport;
};
