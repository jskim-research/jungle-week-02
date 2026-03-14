#include "Editor/Public/Camera/EditorViewportClient.h"
#include "Editor/Public/Camera/EditorCameraConfig.h"

static FEditorCameraControllerConfig CreateDefaultConfig()
{
    FEditorCameraControllerConfig Config;
    Config.TranslationAcceleration = 2500.0f;
    Config.TranslationDamping = 10.0f;
    Config.RotationSpeed = 0.15f;
    Config.RotationDamping = 10.0f;
    Config.ZoomSpeed = 2000.0f;
    Config.ZoomDamping = 5.0f;
    Config.MinPitchDegrees = -89.0f;
    Config.MaxPitchDegrees = 89.0f;
    Config.PanSpeed = 1.0f;
    Config.OrbitRotationSpeed = 1.0f;
    Config.ZoomSpeed = 2000.0f;
    return Config;
}

FEditorViewportClient::FEditorViewportClient() : CameraController(CreateDefaultConfig())
{
    CameraTransform.Position = FVector(0.0f, -300.0f, 150.0f);
    CameraTransform.YawDegrees = 90.0f;
    CameraTransform.PitchDegrees = -26.5f;
}

void FEditorViewportClient::Tick(float DeltaTime)
{
    CameraController.Update(CameraTransform, ViewState, Input, DeltaTime);
}

void FEditorViewportClient::ResetInput() {
    Input.Reset();
}

FMatrix FEditorViewportClient::BuildViewMatrix() const
{
    FVector Eye, Forward, Right, Up;
    CameraTransform.GetViewBasis(Eye, Forward, Right, Up);
    FMatrix ViewMatrix;

    // X(Right)
    ViewMatrix.M[0][0] = Right.X;
    ViewMatrix.M[1][0] = Right.Y;
    ViewMatrix.M[2][0] = Right.Z;
    ViewMatrix.M[3][0] = -(Right.X * Eye.X + Right.Y * Eye.Y + Right.Z * Eye.Z);

    // Y(Up)
    ViewMatrix.M[0][1] = Up.X;
    ViewMatrix.M[1][1] = Up.Y;
    ViewMatrix.M[2][1] = Up.Z;
    ViewMatrix.M[3][1] = -(Up.X * Eye.X + Up.Y * Eye.Y + Up.Z * Eye.Z);

    // Z(Forward)
    ViewMatrix.M[0][2] = Forward.X;
    ViewMatrix.M[1][2] = Forward.Y;
    ViewMatrix.M[2][2] = Forward.Z;
    ViewMatrix.M[3][2] = -(Forward.X * Eye.X + Forward.Y * Eye.Y + Forward.Z * Eye.Z);

    // W
    ViewMatrix.M[0][3] = 0.0f;
    ViewMatrix.M[1][3] = 0.0f;
    ViewMatrix.M[2][3] = 0.0f;
    ViewMatrix.M[3][3] = 1.0f;

    return ViewMatrix;
}

FMatrix FEditorViewportClient::BuildProjectionMatrix(int32 WinWidth, int32 WinHeight) const
{
    FMatrix ProjMatrix;
    for (int32 i = 0; i < 4; ++i)
    {
        for (int32 j = 0; j < 4; ++j)
        {
            ProjMatrix.M[i][j] = 0.0f;
        }
    }
    if (WinHeight == 0)
    {
        WinHeight = 1;
    }
    const float PI = 3.14159265f;
    float       AspectRatio = (float)WinWidth / WinHeight;
    float       OutFovY = ViewState.VerticalFovDegrees * (PI / 180.0f);
    float       NearPlane = ViewState.NearPlane;
    float       FarPlane = ViewState.FarPlane;
    if (ViewState.ProjectionMode == EEditorProjectionMode::Perspective)
    {
        float YScale = 1.0f / std::tan(OutFovY / 2.0f);
        float XScale = YScale / AspectRatio;
        ProjMatrix.M[0][0] = XScale;
        ProjMatrix.M[1][1] = YScale;
        ProjMatrix.M[2][2] = FarPlane / (FarPlane - NearPlane);
        ProjMatrix.M[3][2] = -(NearPlane * FarPlane) / (FarPlane - NearPlane);
        ProjMatrix.M[2][3] = 1.0f;
    }
    else
    {
        float OrthoWidth = ViewState.OrthoWidth;
        float OrthoHeight = OrthoWidth / AspectRatio;
        ProjMatrix.M[0][0] = 2.0f / OrthoWidth;
        ProjMatrix.M[1][1] = 2.0f / OrthoHeight;
        ProjMatrix.M[2][2] = 1.0f / (FarPlane - NearPlane);
        ProjMatrix.M[3][2] = -NearPlane / (FarPlane - NearPlane);
        ProjMatrix.M[3][3] = 1.0f;
    }

    return ProjMatrix;
}

void FEditorViewportClient::SetCameraLocation(const FVector &InLocation)
{
    CameraTransform.Position = InLocation;
    CameraController.ResetVelocity();
}

void FEditorViewportClient::SetCameraRotation(float InYawDegrees, float InPitchDegrees,
                                              float InRollDegrees)
{
    CameraTransform.YawDegrees = InYawDegrees;
    CameraTransform.PitchDegrees = FEditorViewportClient::Clamp(InPitchDegrees, -89.0f, 89.0f);
    CameraTransform.RollDegrees = InRollDegrees;
    CameraController.ResetVelocity();
}

void FEditorViewportClient::SetCameraFov(float InVerticalFovDegrees)
{
    ViewState.VerticalFovDegrees = FEditorViewportClient::Clamp(InVerticalFovDegrees, 5.0f, 170.0f);
}

float FEditorViewportClient::Clamp(float InValue, float InMinValue, float InMaxValue)
{
    return (InValue < InMinValue) ? InMinValue : (InValue > InMaxValue ? InMaxValue : InValue);
}