#include "Engine/Source/Editor/Public/Camera/EditorViewportClient.h" //TODO: path 등록 후 수정 필요
#include "Engine/Source/Editor/Public/Camera/EditorCameraConfig.h"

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

CEditorViewportClient::CEditorViewportClient()
    : CameraController(CreateDefaultConfig())
{
    CameraTransform.Position = FVector(0.0f, -500.0f, 250.0f);
    CameraTransform.YawDegrees = 90.0f;
    CameraTransform.PitchDegrees = -15.0f;
}

void CEditorViewportClient::Tick(float DeltaTime)
{
    CameraController.Update(CameraTransform, ViewState, Input, DeltaTime);
}

void CEditorViewportClient::ResetInput()
{
    Input = FEditorCameraInput(); }

FMatrix CEditorViewportClient::BuildViewMatrix()
{
    FVector Eye, Forward, Right, Up;
    CameraTransform.GetViewBasis(Eye, Forward, Right, Up);
    //이것들로 u,v,n 벡터를 구해서 행렬에 하나씩 넣는 방식인데
    //unreal에서의 명칭은 각각 Right, Up, Forward(-n)입니다.
    FMatrix ViewMatrix;

    //X(Right)
    ViewMatrix.M[0][0] = Right.X;
    ViewMatrix.M[1][0] = Right.Y;
    ViewMatrix.M[2][0] = Right.Z;
    ViewMatrix.M[3][0] = -(Right.X * Eye.X + Right.Y * Eye.Y + Right.Z * Eye.Z);

    //Y(Up)
    ViewMatrix.M[0][1] = Up.X;
    ViewMatrix.M[1][1] = Up.Y;
    ViewMatrix.M[2][1] = Up.Z;
    ViewMatrix.M[3][1] = -(Up.X * Eye.X + Up.Y * Eye.Y + Up.Z * Eye.Z);

    //Z axis(Forward)
    ViewMatrix.M[0][2] = Forward.X;
    ViewMatrix.M[1][2] = Forward.Y;
    ViewMatrix.M[2][2] = Forward.Z;
    ViewMatrix.M[3][2] = -(Forward.X * Eye.X + Forward.Y * Eye.Y + Forward.Z * Eye.Z);

    //W
    ViewMatrix.M[0][3] = 0.0f;
    ViewMatrix.M[1][3] = 0.0f;
    ViewMatrix.M[2][3] = 0.0f;
    ViewMatrix.M[3][3] = 1.0f;

    return ViewMatrix;
}

FMatrix CEditorViewportClient::BuildProjectionMatrix(int32 WinWidth, int32 WinHeight)
{
    FMatrix ProjMatrix;
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            ProjMatrix.M[i][j] = 0.0f;
        }
    }
    if (WinHeight == 0)
    {
        WinHeight = 1;
    }

    float AspectRatio = static_cast<float>(WinWidth) / static_cast<float>(WinHeight);

    float OutFovY = ViewState.VerticalFovDegrees * (3.14159265f / 180.0f);

    float YScale = 1.0f / std::tan(OutFovY / 2.0f);
    float XScale = YScale / AspectRatio;

    float NearPlane = ViewState.NearPlane;
    float FarPlane = ViewState.FarPlane;

    ProjMatrix.M[0][0] = XScale;
    ProjMatrix.M[1][1] = YScale;

    //[0, 1] DirectX, Unreal
    ProjMatrix.M[2][2] = FarPlane / (FarPlane - NearPlane);
    ProjMatrix.M[3][2] = -(NearPlane * FarPlane) / (FarPlane - NearPlane);

    ProjMatrix.M[2][3] = 1.0f;

    return ProjMatrix;
}