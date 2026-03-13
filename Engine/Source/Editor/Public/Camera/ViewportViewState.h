#pragma once
//BrechtToDo: 여기에 들어갈 상세한 모드들 생각하고, 일단 가장 간단한 것부터 구현.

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
    float Fov = 60.0f;
    float AspectRatio = 1.777f;
    float NearPlane = 1.0f; // near clip distance
    float FarPlane = 100000.0f; // far clip distance
    bool bOrbitMode = false;
    bool bControllingActorView = false;
};
