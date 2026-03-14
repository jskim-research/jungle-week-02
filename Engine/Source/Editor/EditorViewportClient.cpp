#include "EditorViewportClient.h"
#include "Runtime/Core/Public/HAL/Platform.h"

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

void FEditorViewportClient::SetScreenView(FScreenView *InScreenView) { ScreenView = InScreenView; }

void FEditorViewportClient::Draw(int32 InWindowWidth, int32 InWindowHeight)
{
    (void)InWindowWidth;
    (void)InWindowHeight;

    // TODO:
    // 여기서는 행렬 계산을 하지 않음.
    // 별도 SceneViewMatrixBuilder / ScreenView 브리지에서
    // CameraState + ViewState + viewport size를 받아 View/Projection을 생성한 뒤 Draw 호출.
    //
    // 예시:
    // FSceneViewMatrices Matrices = MatrixBuilder->Build(CameraState, ViewState, InWindowWidth,
    // InWindowHeight); ScreenView->Draw(Matrices, ...);
}

float FEditorViewportClient::Clamp(float InValue, float InMinValue, float InMaxValue)
{
    return (InValue < InMinValue) ? InMinValue : (InValue > InMaxValue ? InMaxValue : InValue);
}