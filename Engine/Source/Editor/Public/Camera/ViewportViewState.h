#pragma once

#include "Runtime/Core/Public/Math/Vector.h"

enum class EEditorProjectionMode
{
    Perspective,
    Orthographic,
};

struct FEditorViewportViewState
{
    EEditorProjectionMode ProjectionMode = EEditorProjectionMode::Perspective;

    float VerticalFovDegrees = 60.0f;
    float NearPlane = 1.0f;
    float FarPlane = 100000.0f;
    float OrthoWidth = 2048.0f;

    float GetOrbitDistance(const FVector &InPosition, const FVector &InPivot) const
    {
        return (InPosition - InPivot).Length();
    }
};