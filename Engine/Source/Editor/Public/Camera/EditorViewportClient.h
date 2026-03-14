#pragma once

#include "EditorCameraConfig.h"
#include "EditorCameraController.h"
#include "EditorCameraInput.h"
#include "EditorViewportCameraState.h"
#include "Runtime/Core/Public/Math/Matrix.h"
#include "ViewportViewState.h"

class FScreenView;

class FEditorViewportClient
{
  public:
    FEditorViewportClient();

    void Tick(float InDeltaTime);
    void ApplyCameraInput(const FEditorCameraInput &InInput, float InDeltaTime);
    FEditorCameraInput &GetMutableInput() { return Input; }
    const FEditorViewportCameraState &GetCameraTransform() const { return CameraTransform; }
    FEditorViewportCameraState       &GetMutableCameraTransform() { return CameraTransform; }

    const FEditorViewportViewState &GetViewState() const { return ViewState; }
    FEditorViewportViewState       &GetMutableViewState() { return ViewState; }
    void                            ResetInput();
    
    FMatrix BuildViewMatrix() const;
    FMatrix BuildProjectionMatrix(int32 InWindowWidth, int32 InWindowHeight) const;

    void SetCameraLocation(const FVector &InLocation);
    void SetCameraRotation(float InYawDegrees, float InPitchDegrees, float InRollDegrees = 0.0f);
    void SetCameraFov(float InVerticalFovDegrees);

    void SetScreenView(FScreenView *InScreenView);
    void Draw(int32 InWindowWidth, int32 InWindowHeight);

  private:
    static float Clamp(float InValue, float InMinValue, float InMaxValue);

  private:
    FEditorViewportCameraState  CameraTransform;
    FEditorViewportViewState    ViewState;
    FEditorCameraController     CameraController;
    FEditorCameraInput          Input;
    FScreenView                *ScreenView = nullptr;
};