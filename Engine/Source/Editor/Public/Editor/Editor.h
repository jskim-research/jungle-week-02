#pragma once

class SControlPanel;
class SPropertyPanel;
class SOutputLog;

class FEditor
{
  public:
    void Init();
    void Tick();
    void Exit();

  private:
    SControlPanel  *ControlPanel = nullptr;
    SPropertyPanel *PropertyPanel = nullptr;
    SOutputLog     *OutputLog = nullptr;
};
