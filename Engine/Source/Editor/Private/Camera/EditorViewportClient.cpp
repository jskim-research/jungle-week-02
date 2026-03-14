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
    return FMatrix();
}

FMatrix CEditorViewportClient::BuildProjectionMatrix(int32 WinWidth, int32 WinHeight)
{
    return FMatrix();
}
