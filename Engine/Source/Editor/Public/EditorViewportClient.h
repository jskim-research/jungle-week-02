#pragma once
#include "Editor/public/Camera/EditorCameraConfig.h"
#include "Editor/public/Camera/EditorCameraController.h"
#include "Editor/public/Camera/EditorCameraInput.h"
#include "Editor/public/Camera/EditorViewportCameraTransform.h"
#include "Editor/public/Camera/EditorViewportViewState.h"
#include "Editor/public/Camera/ComputedView.h"
#include "Editor/public/Camera/ViewportViewBuilder.h"
#include "Runtime/Core/Public/Math/Vector.h"
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"
#include "Engine/Source/Runtime/Renderer/public/SceneView.h"
#include "Math/Rotator.h"

class FSceneView;
class UWorld;
class FEditorViewportClient
{
  public:
    UWorld *World = nullptr;
    FEditorViewportClient(const FEditorCameraControllerConfig &InConfig);

    void Tick(float InDeltaTime);
    void ApplyCameraInput(const FEditorCameraInput &InInput, float InDeltaTime);

    const FViewportCameraTransform &GetCameraState() const { return CameraState; }

    FViewportCameraTransform &GetMutableCameraState() { return CameraState; }

    const FEditorViewportViewState &GetViewState() const { return ViewState; }

    FEditorViewportViewState &GetMutableViewState() { return ViewState; }

    void SetCameraLocation(const FVector &InLocation);
    void SetCameraRotation(float InYawDegrees, float InPitchDegrees, float InRollDegrees = 0.0f);
    void SetCameraFov(float InVerticalFovDegrees);
    FVector GetCameraLocation() const;
    void GetCameraRotation(float &OutYawDegrees, float &OutPitchDegrees, float &OutRollDegrees) const;
    float GetCameraFov() const;

    void SetScreenView(FSceneView *InScreenView);

    void Draw(float InViewportWidth, float InViewportHeight);

    //void InputKey();
    //void InputAxis();
    void SetWorld(UWorld *InWorld);

  private:
    static float Clamp(float InValue, float InMinValue, float InMaxValue);

        void Update(FViewportCameraTransform &InOutCameraState,
                FEditorViewportViewState &InOutViewState, const FEditorCameraInput &InInput,
                float InDeltaTime);

    void ResetVelocity();

  private:
    void UpdateRotation(FViewportCameraTransform &InOutCameraState,
                        const FEditorCameraInput &InInput, float InDeltaTime);

    void UpdateFreeMove(FViewportCameraTransform &InOutCameraState,
                        const FEditorCameraInput &InInput, float InDeltaTime);

    void UpdatePan(FViewportCameraTransform       &InOutCameraState,
                   const FEditorViewportViewState &InViewState, const FEditorCameraInput &InInput,
                   float InDeltaTime);

    void UpdateZoom(FViewportCameraTransform &InOutCameraState,
                    FEditorViewportViewState &InOutViewState, const FEditorCameraInput &InInput,
                    float InDeltaTime);

  private:
    FEditorCameraControllerConfig Config;
    FVector                       LinearVelocity = FVector(0.0f, 0.0f, 0.0f);
    float                         FovVelocity = 0.0f;

    FViewportCameraTransform   CameraState;
    FEditorViewportViewState   ViewState;
    FEditorCameraController    CameraController;
    FSceneView                *ScreenView = nullptr;
};