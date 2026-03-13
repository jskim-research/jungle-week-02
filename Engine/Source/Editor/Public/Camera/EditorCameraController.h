#pragma once
#include "../../../Runtime/Core/Public/Math/FVector.h"
#include "EditorCameraTransformState.h"
#include "EditorCameraInput.h"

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