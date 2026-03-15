#include "Editor/Public/Camera/EditorCameraController.h"
#include "Editor/Public/Camera/EditorCameraConfig.h"
#include "Editor/Public/Camera/EditorCameraInput.h"
#include "Editor/Public/Camera/EditorViewportViewState.h"
#include "Editor/Public/Camera/EditorViewportCameraState.h"
#include <algorithm>
#include <cmath>

FEditorCameraController::FEditorCameraController(const FEditorCameraControllerConfig &InConfig)
    : Config(InConfig)
{
}

void FEditorCameraController::Update(FEditorViewportCameraState &InOutCameraState,
                                     FEditorViewportViewState   &InOutViewState,
                                     const FEditorCameraInput &InInput, float InDeltaTime)
{
    UpdateRotation(InOutCameraState, InInput, InDeltaTime);

    if (InInput.ControlMode != EEditorCameraControlMode::Rotate)
    {
        UpdateFreeMove(InOutCameraState, InInput, InDeltaTime);
    }

    if (InInput.ControlMode == EEditorCameraControlMode::Pan)
    {
        UpdatePan(InOutCameraState, InOutViewState, InInput, InDeltaTime);
    }

    UpdateZoom(InOutCameraState, InOutViewState, InInput, InDeltaTime);
}

void FEditorCameraController::ResetVelocity()
{
    LinearVelocity = FVector(0.0f, 0.0f, 0.0f);
    FovVelocity = 0.0f;
}

void FEditorCameraController::UpdateRotation(FEditorViewportCameraState &InOutCameraState,
                                             const FEditorCameraInput &InInput, float InDeltaTime)
{
    if (InInput.ControlMode != EEditorCameraControlMode::Rotate)
    {
        return;
    }

    const float RotationScale = Config.RotationSpeed;

    InOutCameraState.YawDegrees += InInput.YawDelta * RotationScale;
    InOutCameraState.PitchDegrees += InInput.PitchDelta * RotationScale;

    InOutCameraState.PitchDegrees =
        Clamp(InOutCameraState.PitchDegrees, Config.MinPitchDegrees, Config.MaxPitchDegrees);

    InOutCameraState.RollDegrees = 0.0f;
}

void FEditorCameraController::UpdateFreeMove(FEditorViewportCameraState &InOutCameraState,
                                             const FEditorCameraInput &InInput, float InDeltaTime)
{
    FVector Acceleration(0.0f, 0.0f, 0.0f);
    Acceleration += InOutCameraState.GetForward() * InInput.MoveForward;
    Acceleration += InOutCameraState.GetRight() * InInput.MoveRight;
    Acceleration += InOutCameraState.GetUp() * InInput.MoveUpLocal;
    Acceleration += FVector(0.0f, 0.0f, 1.0f) * InInput.MoveUpWorld;

    LinearVelocity += Acceleration * Config.TranslationAcceleration * InDeltaTime;

    const float DampingScale = (std::max)(0.0f, 1.0f - (Config.TranslationDamping * InDeltaTime));
    LinearVelocity *= DampingScale;

    InOutCameraState.Position += LinearVelocity * InDeltaTime;

    if (InOutCameraState.bUseOrbitPivot)
    {
        InOutCameraState.Pivot += LinearVelocity * InDeltaTime;
    }
}

void FEditorCameraController::UpdateOrbit(FEditorViewportCameraState     &InOutCameraState,
                                          const FEditorViewportViewState &InViewState,
                                          const FEditorCameraInput &InInput, float InDeltaTime)
{
    (void)InDeltaTime;

    InOutCameraState.bUseOrbitPivot = true;

    const float OrbitDistance =
        InViewState.GetOrbitDistance(InOutCameraState.Position, InOutCameraState.Pivot);

    const float RotationScale = Config.OrbitRotationSpeed;
    InOutCameraState.YawDegrees += InInput.YawDelta * RotationScale;
    InOutCameraState.PitchDegrees += InInput.PitchDelta * RotationScale;
    InOutCameraState.PitchDegrees =
        Clamp(InOutCameraState.PitchDegrees, Config.MinPitchDegrees, Config.MaxPitchDegrees);

    InOutCameraState.Position =
        InOutCameraState.Pivot - (InOutCameraState.GetForward() * OrbitDistance);
}

void FEditorCameraController::UpdatePan(FEditorViewportCameraState     &InOutCameraState,
                                        const FEditorViewportViewState &InViewState,
                                        const FEditorCameraInput &InInput, float InDeltaTime)
{
    (void)InViewState;

    const float   PanScale = Config.PanSpeed;
    const FVector RightOffset = InOutCameraState.GetRight() * (-InInput.PanX * PanScale);
    const FVector UpOffset = InOutCameraState.GetUp() * (InInput.PanY * PanScale);
    const FVector Delta = RightOffset + UpOffset;

    InOutCameraState.Position += Delta;
    InOutCameraState.Pivot += Delta;
}

void FEditorCameraController::UpdateZoom(FEditorViewportCameraState &InOutCameraState,
                                         FEditorViewportViewState   &InOutViewState,
                                         const FEditorCameraInput &InInput, float InDeltaTime)
{
    if (std::abs(InInput.Zoom) <= 0.001f)
    {
        return;
    }

    if (InOutViewState.ProjectionMode == EEditorProjectionMode::Perspective)
    {
        const float ZoomDistance =
            InInput.Zoom * Config.ZoomSpeed * Config.ZoomTranslationScale * InDeltaTime;
        InOutCameraState.Position += InOutCameraState.GetForward() * ZoomDistance;
    }
    else
    {
        InOutViewState.OrthoWidth =
            Clamp(InOutViewState.OrthoWidth - (InInput.Zoom * Config.ZoomSpeed * InDeltaTime), 1.0f,
                  1000000.0f);
    }
}

float FEditorCameraController::Clamp(float InValue, float InMinValue, float InMaxValue)
{
    return (InValue < InMinValue) ? InMinValue : (InValue > InMaxValue ? InMaxValue : InValue);
}