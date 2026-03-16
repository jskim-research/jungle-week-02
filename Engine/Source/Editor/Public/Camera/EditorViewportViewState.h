#pragma once

#include "Runtime/Core/Public/Math/Vector.h"

enum class EEditorProjectionMode
{
    Perspective,
    Orthographic,
};

struct FEditorViewportViewState
{
    EEditorProjectionMode ProjectionMode = EEditorProjectionMode::Orthographic;

    float VerticalFovDegrees = 60.0f;
    float NearPlane = 1.0f;
    float FarPlane = 100000.0f;
    float OrthoWidth = 128.0f;
};