#pragma once
#include "Runtime/Core/Public/Math/FVector.h"

enum class EEditorProjectionMode
{
    Perspective,
    Orthographic,
};

struct FEditorViewportViewState
{
    EEditorProjectionMode ProjectionMode = EEditorProjectionMode::Perspective;
    float                 VerticalFovDegrees = 60.0f;
    
    float                 NearPlane = 1.0f;     // near clip distance
    float                 FarPlane = 100000.0f; // far clip distance
    float                 OrthoWidth = 2048.0f;

    float                 GetOrbitDistance(const FVector &InPos, const FVector &InPivot)
    {
        return (InPos - InPivot).Length();
    }
};
