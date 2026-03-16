#pragma once

#include "UIPanel.h"
#include <Math/Vector.h>

class SPropertyPanel : public SUIPanel
{
  public:
    SPropertyPanel(FString name);
    ~SPropertyPanel();

    void Render() override;
    void Update(float deltaTime) override;

  private:
    FVector PrimitivePos;
    FVector PrimitiveRot;
    FVector PrimitiveScale;
};
