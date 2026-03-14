#pragma once

struct FEditorCameraControllerConfig
{
    float TranslationAcceleration = 2500.0f;
    float TranslationDamping = 10.0f;

    float RotationSpeed = 0.15f;
    float RotationDamping = 10.0f;

    float ZoomSpeed = 2000.0f;
    float ZoomDamping = 5.0f;

    float MinPitchDegrees = -89.0f;
    float MaxPitchDegrees = 89.0f;

    float PanSpeed = 1.0f;
    float OrbitRotationSpeed = 1.0f;
    float ZoomTranslationScale = 1.0f;
};