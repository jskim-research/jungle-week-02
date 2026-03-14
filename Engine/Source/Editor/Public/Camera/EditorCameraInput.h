#pragma once

enum class EEditorCameraControlMode
{
    None,
    MouseLook,
    Orbit,
    Pan,
};

struct FEditorCameraInput
{
    float MoveForward = 0.0f;
    float MoveRight = 0.0f;
    float MoveUpLocal = 0.0f;
    float MoveUpWorld = 0.0f;

    float YawDelta = 0.0f;
    float PitchDelta = 0.0f;
    float RollDelta = 0.0f;

    float Zoom = 0.0f;

    float PanX = 0.0f;
    float PanY = 0.0f;

    EEditorCameraControlMode ControlMode = EEditorCameraControlMode::None;

    void ResetFrameInput()
    {
        MoveForward = 0.0f;
        MoveRight = 0.0f;
        MoveUpLocal = 0.0f;
        MoveUpWorld = 0.0f;

        YawDelta = 0.0f;
        PitchDelta = 0.0f;
        RollDelta = 0.0f;

        Zoom = 0.0f;
        PanX = 0.0f;
        PanY = 0.0f;

        ControlMode = EEditorCameraControlMode::None;
    }
};