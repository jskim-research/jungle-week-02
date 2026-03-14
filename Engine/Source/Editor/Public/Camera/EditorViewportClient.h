#pragma once
#include "EditorCameraConfig.h"
#include "EditorCameraController.h"
#include "EditorCameraInput.h"
#include "EditorCameraTransformState.h"
#include "Engine/Source/Runtime/Core/Public/Math/FMatrix.h"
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
 * .값을 지정한 범위로 제한하는 헬퍼 함수입니다.
 * 회전을 Quaternion으로 관리하지 않았을 때 생기는 여러 문제를 해결해줍니다.
 * 구체적으로는 카메라가 정확히 위 아래를 보는 경우를 막기 위해 사용합니다.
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