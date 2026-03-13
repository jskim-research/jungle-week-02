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
    float                 Fov = 60.0f;
    float                 AspectRatio = 1.777f;
    float                 NearPlane = 1.0f;     // near clip distance
    float                 FarPlane = 100000.0f; // far clip distance
    bool                  bOrbitMode = false;
    bool                  bControllingActorView = false;
    float                 GetOrbitDistance(const FVector &InPos, const FVector &InPivot)
    {
        return (InPos - InPivot).Length();
    }
};
