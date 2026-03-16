#pragma once

#include "Math/Matrix.h"
#include "Math/Vector.h"

struct FEditorComputedView;

class FSceneView
{
  public:
    void SetComputedView(const FEditorComputedView &InComputedView);

    const FMatrix &GetViewMatrix() const { return ViewMatrix; }
    const FMatrix &GetProjectionMatrix() const { return ProjectionMatrix; }
    const FVector &GetEyePosition() const { return EyePosition; }

    float GetViewWidth() const { return ViewWidth; }
    float GetViewHeight() const { return ViewHeight; }

  private:
    FMatrix ViewMatrix;
    FMatrix ProjectionMatrix;
    FVector EyePosition = FVector(0.0f, 0.0f, 0.0f);
    float   ViewWidth = 1.0f;
    float   ViewHeight = 1.0f;
};