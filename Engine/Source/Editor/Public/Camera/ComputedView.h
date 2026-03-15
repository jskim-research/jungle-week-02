#pragma once
#include "Runtime/Core/Public/Math/Matrix.h"
#include "Runtime/Core/Public/Math/Vector.h"

struct FEditorComputedView
{
    FMatrix ViewMatrix;
    FMatrix ProjectionMatrix;
    FVector EyePosition = FVector(0.0f, 0.0f, 0.0f);
    float ViewWidth = 1.0f;
    float ViewHeight = 1.0f;
};