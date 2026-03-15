#pragma once

#include "UIPanel.h"

class SUIEditableText;
class SUIHorizontalPanel;

class SPropertyPanel : public SUIPanel
{
  public:
    SPropertyPanel(FString name);
    ~SPropertyPanel();

    void Render() override;
    void Update(float deltaTime) override;

  private:
    /*SUIEditableText    *TranslationXEditText;
    SUIEditableText    *TranslationYEditText;
    SUIEditableText    *TranslationZEditText;
    SUIEditableText    *RotationXEditText;
    SUIEditableText    *RotationYEditText;
    SUIEditableText    *RotationZEditText;
    SUIEditableText    *ScaleXEditText;
    SUIEditableText    *ScaleYEditText;
    SUIEditableText    *ScaleZEditText;
    SUIHorizontalPanel *TranslationHorizontalPanel;
    SUIHorizontalPanel *RotationHorizontalPanel;
    SUIHorizontalPanel *ScaleHorizontalPanel;*/
};
