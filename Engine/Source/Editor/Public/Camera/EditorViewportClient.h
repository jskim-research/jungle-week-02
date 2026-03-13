#pragma once
#include "Camera/EditorCameraConfig.h"
#include "Camera/EditorCameraController.h"
#include "Camera/EditorCameraInput.h"
#include "Camera/EditorCameraTransformState.h"
#include "Camera/ViewportViewState.h"

class CEditorViewportClient
{
public:
    CEditorViewportClient();

    void Tick(float DeltaTime);
    void ResetInput();

    FEditorCameraInput                &GetMutableInput() { return Input; }
    const FEditorCameraTransformState &GetCameraTransform() const { return CameraTransform; }
    const FEditorViewportViewState    &GetViewState() const { return ViewState; }

private:
    FEditorCameraTransformState CameraTransform;
    FEditorViewportViewState    ViewState;
    FEditorCameraInput          Input;
    CEditorCameraController     CameraController;
};
