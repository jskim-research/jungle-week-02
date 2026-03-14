#pragma once
#include "EditorCameraConfig.h"
#include "EditorCameraController.h"
#include "EditorCameraInput.h"
#include "EditorCameraTransformState.h"
#include "Engine/Source/Runtime/Core/Public/Math/FMatrix.h"
#include "ViewportViewState.h"

class CEditorViewportClient
{
  public:
    CEditorViewportClient();

    void Tick(float DeltaTime);
    void ResetInput();

    FEditorCameraInput                &GetMutableInput() { return Input; }
    const FEditorCameraTransformState &GetCameraTransform() const { return CameraTransform; }
    const FEditorViewportViewState    &GetViewState() const { return ViewState; }
    FMatrix                            BuildViewMatrix();
    FMatrix                            BuildProjectionMatrix(int32 WinWidth, int32 WinHeight);

  private:
    FEditorCameraTransformState CameraTransform;
    FEditorViewportViewState    ViewState;
    FEditorCameraInput          Input;
    CEditorCameraController     CameraController;
};
