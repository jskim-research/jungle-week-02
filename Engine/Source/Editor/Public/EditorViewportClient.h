#pragma once
#include "Editor/public/Camera/EditorCameraConfig.h"
#include "Editor/public/Camera/EditorCameraController.h"
#include "Editor/public/Camera/EditorCameraInput.h"
#include "Editor/public/Camera/EditorViewportCameraState.h"
#include "Editor/public/Camera/EditorViewportViewState.h"
#include "Runtime/Core/Public/Math/Vector.h"
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"
#include "Math/Rotator.h"

class FScreenView;
class UWorld;
class FEditorViewportClient
{
  public:
    UWorld *World = nullptr;
    FEditorViewportClient();

    void Tick(float InDeltaTime);
    void ApplyCameraInput(const FEditorCameraInput &InInput, float InDeltaTime);

    const FEditorViewportCameraState &GetCameraState() const { return CameraState; }

    FEditorViewportCameraState &GetMutableCameraState() { return CameraState; }

    const FEditorViewportViewState &GetViewState() const { return ViewState; }

    FEditorViewportViewState &GetMutableViewState() { return ViewState; }

    void SetCameraLocation(const FVector &InLocation);
    void SetCameraRotation(float InYawDegrees, float InPitchDegrees, float InRollDegrees = 0.0f);
    void SetCameraFov(float InVerticalFovDegrees);

    void SetScreenView(FScreenView *InScreenView);

    void Draw();

    //void InputKey();
    //void InputAxis();
    void SetWorld(UWorld *InWorld);

  private:
    static float Clamp(float InValue, float InMinValue, float InMaxValue);

  private:
    FEditorViewportCameraState CameraState;
    FEditorViewportViewState   ViewState;
    FEditorCameraController    CameraController;
    FScreenView               *ScreenView = nullptr;
};