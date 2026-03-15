#include "EditorViewportClient.h"
#include "Runtime/Core/Public/HAL/Platform.h"
#include "Runtime/Core/Public/Math/Matrix.h"
#include <cmath>

static FEditorCameraControllerConfig CreateDefaultConfig()
{
    return FEditorCameraControllerConfig{};
}

FEditorViewportClient::FEditorViewportClient() : CameraController(CreateDefaultConfig())
{
    CameraState.Position = FVector(0.0f, -300.0f, 150.0f);
    CameraState.YawDegrees = 90.0f;
    CameraState.PitchDegrees = -26.5f;
}

void FEditorViewportClient::Tick(float InDeltaTime) { (void)InDeltaTime; }

void FEditorViewportClient::ApplyCameraInput(const FEditorCameraInput &InInput, float InDeltaTime)
{
    CameraController.Update(CameraState, ViewState, InInput, InDeltaTime);
}

void FEditorViewportClient::SetCameraLocation(const FVector &InLocation)
{
    CameraState.Position = InLocation;
    CameraController.ResetVelocity();
}

void FEditorViewportClient::SetCameraRotation(float InYawDegrees, float InPitchDegrees,
                                              float InRollDegrees)
{
    CameraState.YawDegrees = InYawDegrees;
    CameraState.PitchDegrees = Clamp(InPitchDegrees, -89.0f, 89.0f);
    CameraState.RollDegrees = InRollDegrees;
    CameraController.ResetVelocity();
}

void FEditorViewportClient::SetCameraFov(float InVerticalFovDegrees)
{
    ViewState.VerticalFovDegrees = Clamp(InVerticalFovDegrees, 5.0f, 170.0f);
}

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

void FEditorViewportClient::SetWorld(UWorld *InWorld) {}

float FEditorViewportClient::Clamp(float InValue, float InMinValue, float InMaxValue)
{
    return (InValue < InMinValue) ? InMinValue : (InValue > InMaxValue ? InMaxValue : InValue);
}