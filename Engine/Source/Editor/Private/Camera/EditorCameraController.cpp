#include "Editor/Public/Camera/EditorCameraController.h"
#include "Editor/Public/Camera/EditorCameraConfig.h"
#include "Editor/Public/Camera/EditorCameraInput.h"
#include "Editor/Public/Camera/EditorViewportCameraState.h"
#include "Editor/Public/Camera/EditorViewportClient.h"
#include "Editor/Public/Camera/ViewportViewState.h"
#include <algorithm>

FEditorCameraController::FEditorCameraController(const FEditorCameraControllerConfig &InConfig)
    : Config(InConfig)
    , LinearVelocity(0.0f, 0.0f, 0.0f)
    , FovVelocity(0.0f)
{
}

void FEditorCameraController::Update(FEditorViewportCameraState &InOutTransform,
                                     FEditorViewportViewState   &InOutViewState,
                                     const FEditorCameraInput &Input, float DeltaTime)
{
    if (Input.bMouseLook || Input.bOrbit)
    {
        InOutTransform.YawDegrees += Input.YawDelta * Config.RotationSpeed;
        InOutTransform.PitchDegrees += Input.PitchDelta * Config.RotationSpeed;
        InOutTransform.PitchDegrees = (InOutTransform.PitchDegrees < Config.MinPitchDegrees)
                                          ? Config.MinPitchDegrees
                                          : (InOutTransform.PitchDegrees > Config.MaxPitchDegrees
                                                 ? Config.MaxPitchDegrees
                                                 : InOutTransform.PitchDegrees);
    }

    UpdateFreeMove(InOutTransform, Input, DeltaTime);

    if (Input.bPan)
    {
        UpdatePan(InOutTransform, InOutViewState, Input, DeltaTime);
    }
    if (Input.bOrbit)
    {
        UpdateOrbit(InOutTransform, InOutViewState, Input, DeltaTime);
    }

    UpdateZoom(InOutTransform, InOutViewState, Input, DeltaTime);
}

void FEditorCameraController::UpdateFreeMove(FEditorViewportCameraState &InOutTransform,
                                             const FEditorCameraInput &InInput, float InDeltaTime)
{
    FVector Acceleration(0.0f, 0.0f, 0.0f);
    Acceleration += InOutTransform.GetForward() * InInput.MoveForward;
    Acceleration += InOutTransform.GetRight() * InInput.MoveRight;
    Acceleration += InOutTransform.GetUp() * InInput.MoveUpLocal;
    Acceleration += FVector(0.0f, 0.0f, 1.0f) * InInput.MoveUpWorld;

    LinearVelocity += Acceleration * Config.TranslationAcceleration * InDeltaTime;
    float DampingScale = (std::max)(0.0f, 1.0f - (Config.TranslationDamping * InDeltaTime));
    LinearVelocity *= DampingScale;

    InOutTransform.Position += LinearVelocity * InDeltaTime;
}

void FEditorCameraController::UpdateOrbit(FEditorViewportCameraState     &InOutTransform,
                                          const FEditorViewportViewState &InViewState,
                                          const FEditorCameraInput &InInput, float InDeltaTime)
{
    FVector Direction = InOutTransform.Position - InOutTransform.Pivot;
    float   Distance = Direction.Length();
    InOutTransform.Position = InOutTransform.Pivot - (InOutTransform.GetForward() * Distance);
}

void FEditorCameraController::UpdatePan(FEditorViewportCameraState     &InOutTransform,
                                        const FEditorViewportViewState &InViewState,
                                        const FEditorCameraInput &InInput, float InDeltaTime)
{
    InOutTransform.Position -= InOutTransform.GetRight() * InInput.PanX *
                               Config.TranslationAcceleration * Config.PanSpeed * InDeltaTime;
    InOutTransform.Position += InOutTransform.GetUp() * InInput.PanY *
                               Config.TranslationAcceleration * Config.PanSpeed * InDeltaTime;
}

void FEditorCameraController::UpdateZoom(FEditorViewportCameraState &InOutTransform,
                                         FEditorViewportViewState   &InOutViewState,
                                         const FEditorCameraInput &InInput, float InDeltaTime)
{
    if (std::abs(InInput.Zoom) > 0.001f)
    {
        InOutTransform.Position +=
            InOutTransform.GetForward() * InInput.Zoom * Config.ZoomSpeed * InDeltaTime;
    }
}
void FEditorCameraController::ResetVelocity()
{
    LinearVelocity = FVector(0.0f, 0.0f, 0.0f);
    FovVelocity = 0.0f;
}