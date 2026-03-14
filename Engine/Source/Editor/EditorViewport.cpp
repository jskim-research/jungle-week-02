#include "Editor/EditorViewport.h"
#include "Editor/EditorViewportClient.h"

FEditorViewport::FEditorViewport(FEditorViewportClient *InViewportClient)
    : ViewportClient(InViewportClient)
{
}

bool FEditorViewport::OnKeyDown(const FKeyEvent &InKeyEvent)
{
    if (HandleImGuiKeyDown(InKeyEvent))
    {
        return true;
    }

    // TODO:
    // InKeyEvent 에서 WASD / QE / Shift 등 읽어서 CameraInput 갱신
    // 예:
    // CameraInput.MoveForward = 1.0f;
    // CameraInput.MoveRight = -1.0f;

    return false;
}

bool FEditorViewport::OnKeyUp(const FKeyEvent &InKeyEvent)
{
    (void)InKeyEvent;

    // TODO:
    // 눌림 해제 반영
    return false;
}

bool FEditorViewport::OnMouseButtonDown(const FPointerEvent &InMouseEvent)
{
    if (HandleImGuiMouseButtonDown(InMouseEvent))
    {
        return true;
    }

    // TODO:
    // Alt + LMB -> Orbit
    // MMB -> Pan
    // RMB -> MouseLook
    // CameraInput.ControlMode 설정

    return false;
}

bool FEditorViewport::OnMouseButtonUp(const FPointerEvent &InMouseEvent)
{
    (void)InMouseEvent;

    CameraInput.ControlMode = EEditorCameraControlMode::None;
    return false;
}

bool FEditorViewport::OnMouseMove(const FPointerEvent &InMouseEvent)
{
    (void)InMouseEvent;

    // TODO:
    // 마우스 델타를 읽어서
    // CameraInput.YawDelta / PitchDelta / PanX / PanY 갱신
    return false;
}

bool FEditorViewport::OnMouseWheel(const FMouseWheelEvent &InWheelEvent)
{
    (void)InWheelEvent;

    // TODO:
    // CameraInput.Zoom 갱신
    return false;
}

void FEditorViewport::Tick(float InDeltaTime)
{
    SubmitCameraInput(InDeltaTime);
    ResetTransientInput();

    if (ViewportClient != nullptr)
    {
        ViewportClient->Tick(InDeltaTime);
    }
}

void FEditorViewport::Draw(int32 InWindowWidth, int32 InWindowHeight)
{
    if (ViewportClient != nullptr)
    {
        ViewportClient->Draw(InWindowWidth, InWindowHeight);
    }
}

void FEditorViewport::SubmitCameraInput(float InDeltaTime)
{
    if (ViewportClient == nullptr)
    {
        return;
    }

    ViewportClient->ApplyCameraInput(CameraInput, InDeltaTime);
}

void FEditorViewport::ResetTransientInput()
{
    CameraInput.YawDelta = 0.0f;
    CameraInput.PitchDelta = 0.0f;
    CameraInput.RollDelta = 0.0f;
    CameraInput.Zoom = 0.0f;
    CameraInput.PanX = 0.0f;
    CameraInput.PanY = 0.0f;
}

bool FEditorViewport::HandleImGuiKeyDown(const FKeyEvent &InKeyEvent)
{
    (void)InKeyEvent;
    return false;
}

bool FEditorViewport::HandleImGuiMouseButtonDown(const FPointerEvent &InMouseEvent)
{
    (void)InMouseEvent;
    return false;
}