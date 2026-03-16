#pragma once

#include "Math/Matrix.h"
#include "Math/Rotator.h"
#include "Math/Vector.h"

struct FEditorComputedView
{
    FMatrix ViewMatrix;
    FMatrix ProjectionMatrix;
    FVector EyePosition = FVector(0.0f, 0.0f, 0.0f);
    float   ViewWidth = 1.0f;
    float   ViewHeight = 1.0f;

    static FEditorComputedView BuildPerspective(const FVector  &CaemeraLocation,
                                                const FRotator &ViewRotation, float InViewWidth,
                                                float InViewHeight, float VerticalFovDegrees,
                                                float NearPlane, float FarPlane);
};