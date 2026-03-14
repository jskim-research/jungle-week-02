#pragma once
#include "Engine/Source/Runtime/Core/Public/Math/FVector.h" //TODO: path 등록 후 수정 필요

enum class EEditorProjectionMode
{
    Perspective,
    Orthographic,
};

enum class EEditorOrthoView
{
    None,
    Top,
    Bottom,
    Left,
    Right,
    Front,
    Back,
};

struct FEditorViewportViewState
{
    EEditorProjectionMode ProjectionMode = EEditorProjectionMode::Perspective;
    float                 VerticalFovDegrees = 60.0f;
    
    float                 NearPlane = 1.0f;     // near clip distance
    float                 FarPlane = 100000.0f; // far clip distance
    float                 OrthoWidth = 2048.0f;
    EEditorOrthoView      OrthoView = EEditorOrthoView::None;

    float                 GetOrbitDistance(const FVector &InPos, const FVector &InPivot)
    {
        return (InPos - InPivot).Length();
    }
};
