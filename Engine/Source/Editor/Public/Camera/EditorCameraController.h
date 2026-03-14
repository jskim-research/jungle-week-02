#pragma once

#include "EditorCameraConfig.h"
#include "EditorCameraInput.h"
#include "EditorViewportCameraState.h"
#include "Runtime/Core/Public/Math/Vector.h"
#include "ViewportViewState.h"

class FEditorCameraController
{
  public:
    FEditorCameraController(const FEditorCameraControllerConfig &InConfig);

    void Update(FEditorViewportCameraState &InOutTransform,
                FEditorViewportViewState &InOutViewState, const FEditorCameraInput &InInput,
                float InDeltaTime);

    void ResetVelocity();

  private:
    void UpdateFreeMove(FEditorViewportCameraState &InOutTransform,
                        const FEditorCameraInput &InInput, float InDeltaTime);

    void UpdateOrbit(FEditorViewportCameraState     &InOutTransform,
                     const FEditorViewportViewState &InViewState, const FEditorCameraInput &InInput,
                     float InDeltaTime);

    void UpdatePan(FEditorViewportCameraState     &InOutTransform,
                   const FEditorViewportViewState &InViewState, const FEditorCameraInput &InInput,
                   float InDeltaTime);

    void UpdateZoom(FEditorViewportCameraState &InOutTransform,
                    FEditorViewportViewState &InOutViewState, const FEditorCameraInput &InInput,
                    float InDeltaTime);

  private:
    FEditorCameraControllerConfig Config;
    FVector                       LinearVelocity = FVector(0.0f, 0.0f, 0.0f);
    float                         FovVelocity = 0.0f;
};