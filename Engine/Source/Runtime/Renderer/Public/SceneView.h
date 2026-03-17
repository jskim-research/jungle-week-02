#pragma once

#include "Math/Matrix.h"
#include "Math/Vector.h"

struct FEditorComputedView;

class FSceneView
{
  public:
    void SetComputedView(const FEditorComputedView &InComputedView);

    const FMatrix &GetCameraMatrix() const { return ViewMatrix; }
    const FMatrix &GetProjectionMatrix() const { return ProjectionMatrix; }
    const FVector &GetEyePosition() const { return EyePosition; }

    float GetCameraWidth() const { return ViewWidth; }
    float GetCameraHeight() const { return ViewHeight; }

    FVector4 ProjectWorldToClip(const FVector &WorldPoint) const;
    bool     IsWorldPointVisible(const FVector &WorldPoint) const;

  private:
    FMatrix ViewMatrix;
    FMatrix ProjectionMatrix;
    FVector EyePosition = FVector(0.0f, 0.0f, 0.0f);
    float   ViewWidth = 1.0f;
    float   ViewHeight = 1.0f;
};