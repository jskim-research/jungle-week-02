#pragma once
#include "../../../Runtime/Core/Public/Math/FVector.h"
#include "EditorCameraTransformState.h"
#include "EditorCameraInput.h"

class CEditorCameraController
{
public:
    CEditorCameraController();

    FVector  LinearVelocity_;
    float FovVelocity_ = 0.0f;

    void Update(FEditorCameraTransformState& InOutTransform, const FEditorViewportViewState& ViewState, const FEditorCameraInput& Input, float DeltaTime);
    void ResetVelocity();
};
