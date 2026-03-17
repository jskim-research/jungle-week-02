#pragma once
#include "UIPanel.h"
class SStatPanel : public SUIPanel
{
  public:
    SStatPanel(FString name);
    ~SStatPanel();

    void Render() override;
    void Update(float deltaTime);
};
