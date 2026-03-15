#pragma once
#include "UIPanel.h"
#include <functional>

class SUIText;
class SUISeparator;
class SUICombo;
class SUIButton;
class SUIEditableText;
class SUICheckbox;
class SUIHorizontalPanel;

class SControlPanel : public SUIPanel
{
  public:
    SControlPanel(FString name);
    ~SControlPanel();

    void Render() override;

    void Update(float deltaTime) override;

  private:
    FString SceneName = "Default";
    bool    bIsOrthogonal = false;
    const float  FOVMin = 0.f;
    const float  FOVMax = 180.f;

    // Temp Value, Get FOV info from camera
    float        FOV = 60.f; 
    // Temp Code, Get Location, rotation info from camera,
    float camPos[3] = {0.479f, 2.618f, -4.136f};
    float camRot[3] = {0.350f, -0.150f, 0.000f};
};
