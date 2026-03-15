#pragma once

class SControlPanel;
class SPropertyPanel;
class SOutputLog;

class FLevelEditor
{
  public:
    void Init();
    void Tick();
    void Exit();

  private:
    SControlPanel  *ControlPanel;
    SPropertyPanel *PropertyPanel;
    SOutputLog     *OutputLog;
};
