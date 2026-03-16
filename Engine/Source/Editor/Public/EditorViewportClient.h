#pragma once
#include "Editor/public/Camera/ComputedView.h"
#include "Editor/public/Camera/EditorCameraConfig.h"
#include "Editor/public/Camera/EditorCameraController.h"
#include "Editor/public/Camera/EditorCameraInput.h"
#include "Editor/public/Camera/EditorViewportCameraState.h"
#include "Editor/public/Camera/EditorViewportViewState.h"
#include "Editor/public/Camera/ViewportViewBuilder.h"
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"
#include "Engine/Source/Runtime/Renderer/public/SceneView.h"
#include "Math/Rotator.h"
#include "Runtime/Core/Public/Math/Vector.h"

class FSceneView;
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

    void    SetCameraLocation(const FVector &InLocation);
    void    SetCameraRotation(float InYawDegrees, float InPitchDegrees, float InRollDegrees = 0.0f);
    void    SetCameraFov(float InVerticalFovDegrees);
    void    SetProjectionMode(EEditorProjectionMode ProjectionMode);
    FVector GetCameraLocation() const;
    void    GetCameraRotation(float &OutYawDegrees, float &OutPitchDegrees,
                              float &OutRollDegrees) const;
    float   GetCameraFov() const;

    void SetScreenView(FSceneView *InScreenView);

    void Draw(float InViewportWidth, float InViewportHeight);

    // void InputKey();
    // void InputAxis();
    void SetWorld(UWorld *InWorld);

  private:
    static float Clamp(float InValue, float InMinValue, float InMaxValue);

  private:
    FEditorViewportCameraState CameraState;
    FEditorViewportViewState   ViewState;
    FEditorCameraController    CameraController;
    FSceneView                *ScreenView = nullptr;
};