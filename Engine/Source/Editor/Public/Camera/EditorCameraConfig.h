#pragma once

struct FEditorCameraControllerConfig
{
    float TranslationAcceleration = 0.0f;
    float TranslationDamping = 0.0f;

    float RotationSpeed = 0.0f;
    float RotationDamping = 0.0f;

    float ZoomSpeed = 0.0f;
    float ZoomDamping = 0.0f;

    float MinPitchDegrees = 0.0f;
    float MaxPitchDegrees = 0.0f;

    float PanSpeed = 0.0f;
    float OrbitRotationSpeed = 0.0f;
    float ZoomTranslationScale = 0.0f;
};