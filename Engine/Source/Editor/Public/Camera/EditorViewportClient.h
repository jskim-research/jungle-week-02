#pragma once
#include "Camera/EditorCameraConfig.h"
#include "Camera/EditorCameraController.h"
#include "Camera/EditorCameraInput.h"
#include "Camera/EditorCameraTransformState.h"
#include "Camera/EditorViewportClient.h"
#include "Camera/ViewportViewState.h"

class CEditorViewportClient
{
public:
    CEditorViewportClient();

    void Tick(float DeltaTime);
    void ResetInput();

    FEditorCameraInput                &GetMutableInput() { return Input_; }
    const FEditorCameraTransformState &GetCameraTransform() const { return CameraTransform_; }
    const FEditorViewportViewState    &GetViewState() const { return ViewState_; }

private:
    FEditorCameraTransformState CameraTransform_;
    FEditorViewportViewState    ViewState_;
    FEditorCameraInput          Input_;
    CEditorCameraController     CameraController_;
};
