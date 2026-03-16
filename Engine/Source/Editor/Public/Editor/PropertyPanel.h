#pragma once

#include "UIPanel.h"
#include <Math/Vector.h>

class FEditorViewportClient;

class SPropertyPanel : public SUIPanel
{
  public:
    SPropertyPanel(FString name);
    ~SPropertyPanel();

    void Render() override;
    void Update(float deltaTime) override;
    void SetCameraportClient(FEditorViewportClient *InEditorViewportClient);

  private:
    FVector PrimitivePos;
    FVector PrimitiveRot;
    FVector PrimitiveScale;

    FEditorViewportClient *EditorViewportClient = nullptr;
};
