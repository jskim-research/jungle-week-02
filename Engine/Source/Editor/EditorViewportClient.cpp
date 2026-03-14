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

void FEditorViewportClient::SetScreenView(FScreenView *InScreenView) { ScreenView = InScreenView; }

void FEditorViewportClient::Draw(int32 InWindowWidth, int32 InWindowHeight)
{
    if (ScreenView == nullptr)
    {
        return;
    }

    const float AspectRatio = (float)InWindowWidth / (float)InWindowHeight;

    // 1. Calculate View Matrix
    FVector Eye, Forward, Right, Up;
    CameraState.GetViewBasis(Eye, Forward, Right, Up);

    // View Matrix (LookAt)
    // Foward = (Target - Eye).GetSafeNormal()
    // Right = Cross(Forward, WorldUp).GetSafeNormal()
    // Up = Cross(Right, Forward)
    // Row 0: R.x, R.y, R.z, -dot(R, Eye)
    // Row 1: U.x, U.y, U.z, -dot(U, Eye)
    // Row 2: F.x, F.y, F.z, -dot(F, Eye)
    // Row 3: 0, 0, 0, 1
    FMatrix ViewMatrix(
        Right.X, Right.Y, Right.Z, -Right.Dot(Eye),
        Up.X, Up.Y, Up.Z, -Up.Dot(Eye),
        Forward.X, Forward.Y, Forward.Z, -Forward.Dot(Eye),
        0.0f, 0.0f, 0.0f, 1.0f
    );

    FMatrix ProjectionMatrix;
    if (ViewState.ProjectionMode == EEditorProjectionMode::Perspective)
    {
        const float HalfFovRad = (ViewState.VerticalFovDegrees * 3.14159265f / 180.0f) * 0.5f;
        const float TanHalfFov = std::tan(HalfFovRad);

        const float m00 = 1.0f / (AspectRatio * TanHalfFov);
        const float m11 = 1.0f / TanHalfFov;
        const float m22 = ViewState.FarPlane / (ViewState.FarPlane - ViewState.NearPlane);
        const float m23 = -(ViewState.FarPlane * ViewState.NearPlane) / (ViewState.FarPlane - ViewState.NearPlane);
        const float m32 = 1.0f;

        ProjectionMatrix = FMatrix(
            m00, 0.0f, 0.0f, 0.0f,
            0.0f, m11, 0.0f, 0.0f,
            0.0f, 0.0f, m22, m23,
            0.0f, 0.0f, m32, 0.0f
        );
    }
    else
    {
        const float OrthoHeight = ViewState.OrthoWidth / AspectRatio;
        const float m00 = 2.0f / ViewState.OrthoWidth;
        const float m11 = 2.0f / OrthoHeight;
        const float m22 = 1.0f / (ViewState.FarPlane - ViewState.NearPlane);
        const float m23 = -ViewState.NearPlane / (ViewState.FarPlane - ViewState.NearPlane);

        ProjectionMatrix = FMatrix(
            m00, 0.0f, 0.0f, 0.0f,
            0.0f, m11, 0.0f, 0.0f,
            0.0f, 0.0f, m22, m23,
            0.0f, 0.0f, 0.0f, 1.0f
        );
    }

    // Pass separately to renderer (ScreenView)
    // ScreenView->SetViewMatrix(ViewMatrix);
    // ScreenView->SetProjectionMatrix(ProjectionMatrix);
    // ScreenView->Draw();
}

float FEditorViewportClient::Clamp(float InValue, float InMinValue, float InMaxValue)
{
    return (InValue < InMinValue) ? InMinValue : (InValue > InMaxValue ? InMaxValue : InValue);
}