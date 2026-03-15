#pragma once

#include "EditorCameraConfig.h"
#include "EditorCameraInput.h"
#include "EditorViewportCameraState.h"
#include "Runtime/Core/Public/Math/Vector.h"
#include "EditorViewportViewState.h"

class FEditorCameraController
{
  public:
    explicit FEditorCameraController(const FEditorCameraControllerConfig &InConfig);

    void Update(FEditorViewportCameraState &InOutCameraState,
                FEditorViewportViewState &InOutViewState, const FEditorCameraInput &InInput,
                float InDeltaTime);

    void ResetVelocity();

  private:
    void UpdateRotation(FEditorViewportCameraState &InOutCameraState,
                        const FEditorCameraInput &InInput, float InDeltaTime);

    void UpdateFreeMove(FEditorViewportCameraState &InOutCameraState,
                        const FEditorCameraInput &InInput, float InDeltaTime);

    void UpdateOrbit(FEditorViewportCameraState     &InOutCameraState,
                     const FEditorViewportViewState &InViewState, const FEditorCameraInput &InInput,
                     float InDeltaTime);

    void UpdatePan(FEditorViewportCameraState     &InOutCameraState,
                   const FEditorViewportViewState &InViewState, const FEditorCameraInput &InInput,
                   float InDeltaTime);

    void UpdateZoom(FEditorViewportCameraState &InOutCameraState,
                    FEditorViewportViewState &InOutViewState, const FEditorCameraInput &InInput,
                    float InDeltaTime);

    static float Clamp(float InValue, float InMinValue, float InMaxValue);

  private:
    FEditorCameraControllerConfig Config;
    FVector                       LinearVelocity = FVector(0.0f, 0.0f, 0.0f);
    float                         FovVelocity = 0.0f;
};