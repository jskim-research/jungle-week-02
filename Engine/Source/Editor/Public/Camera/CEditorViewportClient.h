#pragma once
#include "EditorCameraConfig.h"
#include "EditorCameraController.h"
#include "EditorCameraInput.h"
#include "EditorCameraTransformState.h"
#include "Runtime/Core/Public/Math/Matrix.h"
#include "ViewportViewState.h"
#include <algorithm>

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

    void SetCameraLocation(const FVector &InLocation);
    void SetCameraRotation(float InYawDegrees, float InPitchDegrees, float InRollDegrees = 0.0f);
    void SetCameraFov(float InVerticalFovDegrees);
    inline float Clamp(float Value, float MinValue, float MaxValue);

  private:
    FEditorCameraTransformState CameraTransform;
    FEditorViewportViewState    ViewState;
    FEditorCameraInput          Input;
    CEditorCameraController     CameraController;
};

/**
 * .   ϴ  ԼԴϴ.
 * ȸ Quaternion  ʾ     ذݴϴ.
 * üδ ī޶ Ȯ  Ʒ  츦   մϴ.
 * \param Value
 * \param MinValue
 * \param MaxValue
 * \return 
 */
inline float CEditorViewportClient::Clamp(float Value, float MinValue, float MaxValue)
{
    if (Value < MinValue)
    {
        return MinValue;
    }

    if (Value > MaxValue)
    {
        return MaxValue;
    }

    return Value;
}