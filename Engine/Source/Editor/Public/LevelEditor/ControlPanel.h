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

    void Update(float deltaTime) override;

  private:
    SUIText            *HelloText;
    SUIText            *FPSText;
    SUISeparator       *Separator;
    SUICombo           *PrimitiveCombo;
    SUIButton          *SpawnButton;
    SUIEditableText    *SpawnNumEditText;
    SUIEditableText    *SceneNameEditText;
    SUIButton          *NewSceneButton;
    SUIButton          *SaveSceneButton;
    SUIButton          *LoadSceneButton;
    SUICheckbox        *OrthogonalCheckbox;
    SUIEditableText    *FOVEditText;
    SUIEditableText    *CameraLocXEditText;
    SUIEditableText    *CameraLocYEditText;
    SUIEditableText    *CameraLocZEditText;
    SUIEditableText    *CameraRotXEditText;
    SUIEditableText    *CameraRotYEditText;
    SUIEditableText    *CameraRotZEditText;
    SUIHorizontalPanel *SpawnHorizontalPanel;
    SUIHorizontalPanel *CameraLocHorizontalPanel;
    SUIHorizontalPanel *CameraRotHorizontalPanel;

    std::function<void()> OnClicked;
};
