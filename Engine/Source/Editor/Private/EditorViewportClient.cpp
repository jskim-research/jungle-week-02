#include "EditorViewportClient.h"
#include "Editor/public/Camera/EditorViewportCameraTransform.h"
#include "Input/InputEvent.h"
#include "Runtime/Core/Public/HAL/Platform.h"
#include "Runtime/Core/Public/Math/CameraMath.h"
#include "Runtime/Core/Public/Math/Matrix.h"
#include "Runtime/Core/Public/Math/Vector.h"
#include "Runtime/Core/Public/Math/Rotator.h"
#include <algorithm>
#include <cmath>

namespace
{
    float ClampFloat(float InValue, float InMinValue, float InMaxValue)
    {
        return (InValue < InMinValue) ? InMinValue : (InValue > InMaxValue ? InMaxValue : InValue);
    }

    FRotator MakeRotator(float InYawDegrees, float InPitchDegrees, float InRollDegrees)
    {
        FRotator Result;
        Result.Yaw = InYawDegrees;
        Result.Pitch = InPitchDegrees;
        Result.Roll = InRollDegrees;
        return Result;
    }
} // namespace

FEditorViewportClient::FEditorViewportClient(const FEditorCameraControllerConfig &InConfig)
    : Config(InConfig)
{
    CameraState.SetLocation(FVector(0.0f, 0.0f, 0.0f));
    CameraState.SetRotation(MakeRotator(0.0f, 0.0f, 0.0f));
}
// TODO

bool FEditorViewportClient::InputKey(EKey Key, EInputEvent Event) { return false; }
void FEditorViewportClient::SetCameraLocation(const FVector &InLocation)
{
    CameraState.SetLocation(InLocation);
}

FVector FEditorViewportClient::GetCameraLocation() const { return CameraState.GetLocation(); }

void FEditorViewportClient::SetCameraRotation(float InYawDegrees, float InPitchDegrees,
                                              float InRollDegrees)
{
    FRotator Rotation =
        MakeRotator(InYawDegrees, ClampFloat(InPitchDegrees, -89.0f, 89.0f), InRollDegrees);

    CameraState.SetRotation(Rotation);
}

void FEditorViewportClient::GetCameraRotation(float &OutYawDegrees, float &OutPitchDegrees,
                                              float &OutRollDegrees) const
{
    const FRotator &Rotation = CameraState.GetRotation();
    OutYawDegrees = Rotation.Yaw;
    OutPitchDegrees = Rotation.Pitch;
    OutRollDegrees = Rotation.Roll;
}

void FEditorViewportClient::SetCameraFov(float InVerticalFovDegrees)
{
    ViewState.VerticalFovDegrees = ClampFloat(InVerticalFovDegrees, 5.0f, 170.0f);
}

float FEditorViewportClient::GetCameraFov() const { return ViewState.VerticalFovDegrees; }

void FEditorViewportClient::SetScreenView(FSceneView *InScreenView) { ScreenView = InScreenView; }

void FEditorViewportClient::Draw(float InViewportWidth, float InViewportHeight)
{
    if (ScreenView == nullptr)
    {
        return;
    }

    const FEditorComputedView ComputedView =
        FViewportViewBuilder::Build(CameraState, ViewState, InViewportWidth, InViewportHeight);

    ScreenView->SetComputedView(ComputedView);
}

void FEditorViewportClient::SetWorld(UWorld *InWorld) { World = InWorld; }

void FEditorViewportClient::Update(FViewportCameraTransform &InOutCameraState,
                                     FEditorViewportViewState &InOutViewState,
                                     const FEditorCameraInput &InInput, float InDeltaTime)
{
    UpdateRotation(InOutCameraState, InInput, InDeltaTime);
    UpdateFreeMove(InOutCameraState, InInput, InDeltaTime);
    UpdatePan(InOutCameraState, InOutViewState, InInput, InDeltaTime);
    UpdateZoom(InOutCameraState, InOutViewState, InInput, InDeltaTime);
}

void FEditorViewportClient::ResetVelocity()
{
    LinearVelocity = FVector(0.0f, 0.0f, 0.0f);
    FovVelocity = 0.0f;
}

void FEditorViewportClient::UpdateRotation(FViewportCameraTransform &InOutCameraState,
                                             const FEditorCameraInput &InInput, float InDeltaTime)
{
    (void)InDeltaTime;

    if (InInput.ControlMode != EEditorCameraControlMode::Rotate)
    {
        return;
    }

    FRotator Rotation = InOutCameraState.GetRotation();

    Rotation.Yaw += InInput.YawDelta * Config.RotationSpeed;
    Rotation.Pitch += InInput.PitchDelta * Config.RotationSpeed;
    Rotation.Pitch = ClampFloat(Rotation.Pitch, Config.MinPitchDegrees, Config.MaxPitchDegrees);
    Rotation.Roll = 0.0f;

    InOutCameraState.SetRotation(Rotation);
}

void FEditorViewportClient::UpdateFreeMove(FViewportCameraTransform &InOutCameraState,
                                             const FEditorCameraInput &InInput, float InDeltaTime)
{
    FVector Acceleration(0.0f, 0.0f, 0.0f);
    Acceleration += FCameraMath::GetForward(InOutCameraState) * InInput.MoveForward;
    Acceleration += FCameraMath::GetRight(InOutCameraState) * InInput.MoveRight;
    Acceleration += FCameraMath::GetUp(InOutCameraState) * InInput.MoveUpLocal;
    Acceleration += FVector(0.0f, 0.0f, 1.0f) * InInput.MoveUpWorld;

    LinearVelocity += Acceleration * Config.TranslationAcceleration * InDeltaTime;

    const float DampingScale = (std::max)(0.0f, 1.0f - (Config.TranslationDamping * InDeltaTime));
    LinearVelocity *= DampingScale;

    FVector Location = InOutCameraState.GetLocation();
    Location += LinearVelocity * InDeltaTime;
    InOutCameraState.SetLocation(Location);
}

void FEditorViewportClient::UpdatePan(FViewportCameraTransform       &InOutCameraState,
                                        const FEditorViewportViewState &InViewState,
                                        const FEditorCameraInput &InInput, float InDeltaTime)
{
    (void)InViewState;
    (void)InDeltaTime;

    if (InInput.ControlMode != EEditorCameraControlMode::Pan)
    {
        return;
    }

    const float   PanScale = Config.PanSpeed;
    const FVector RightOffset =
        FCameraMath::GetRight(InOutCameraState) * (-InInput.PanX * PanScale);
    const FVector UpOffset = FCameraMath::GetUp(InOutCameraState) * (InInput.PanY * PanScale);
    const FVector Delta = RightOffset + UpOffset;

    FVector Location = InOutCameraState.GetLocation();
    Location += Delta;
    InOutCameraState.SetLocation(Location);
}

void FEditorViewportClient::UpdateZoom(FViewportCameraTransform &InOutCameraState,
                                         FEditorViewportViewState &InOutViewState,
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

        FVector Location = InOutCameraState.GetLocation();
        Location += FCameraMath::GetForward(InOutCameraState) * ZoomDistance;
        InOutCameraState.SetLocation(Location);
    }
    else
    {
        InOutViewState.OrthoWidth =
            ClampFloat(InOutViewState.OrthoWidth - (InInput.Zoom * Config.ZoomSpeed * InDeltaTime),
                       1.0f, 1000000.0f);
    }
}

float FEditorViewportClient::Clamp(float InValue, float InMinValue, float InMaxValue)
{
    return ClampFloat(InValue, InMinValue, InMaxValue);
}

float FEditorViewportClient::Clamp(float InValue, float InMinValue, float InMaxValue)
{
    return ClampFloat(InValue, InMinValue, InMaxValue);
}
bool FEditorViewportClient::CapturedMouseMove(int32 DeltaX, int32 DeltaY) { return false; }

void FEditorViewportClient::ProcessClick(int32 X, int32 Y) {}

bool FEditorViewportClient::IsClickRelease(int32 X, int32 Y) const { return false; }
