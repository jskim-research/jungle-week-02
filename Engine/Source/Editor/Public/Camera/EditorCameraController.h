#pragma once
#include "Engine/Source/Runtime/Core/Public/Math/FVector.h" //TODO: path 등록 후 수정 필요
#include "EditorCameraInput.h"
#include "EditorCameraTransformState.h"
#include "EditorCameraConfig.h"

class CEditorCameraController
{
  public:
    CEditorCameraController(const FEditorCameraControllerConfig &InConfig);

    void Update(FEditorCameraTransformState    &InOutTransform,
                const FEditorViewportViewState &ViewState, const FEditorCameraInput &Input,
                float DeltaTime);
    void ResetVelocity();

  private:
    FEditorCameraControllerConfig Config;

    FVector LinearVelocity;
    float   FovVelocity = 0.0f;
};