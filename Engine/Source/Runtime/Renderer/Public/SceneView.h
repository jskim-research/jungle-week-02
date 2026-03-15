#pragma once
#include "Editor/public/Camera/ComputedView.h"

class FSceneView
{
  public:
    void SetComputedView(const FEditorComputedView &InComputedView)
    {
        ViewMatrix = InComputedView.ViewMatrix;
        ProjectionMatrix = InComputedView.ProjectionMatrix;
        EyePosition = InComputedView.EyePosition;
        ViewWidth = InComputedView.ViewWidth;
        ViewHeight = InComputedView.ViewHeight;
    }

    const FMatrix &GetViewMatrix() const { return ViewMatrix; }
    const FMatrix &GetProjectionMatrix() const { return ProjectionMatrix; }
    const FVector &GetEyePosition() const { return EyePosition; }

  private:
    FMatrix ViewMatrix;
    FMatrix ProjectionMatrix;
    FVector EyePosition;
    float   ViewWidth = 1.0f;
    float   ViewHeight = 1.0f;
};