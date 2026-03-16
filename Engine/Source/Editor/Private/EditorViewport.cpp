#include "Editor/public/EditorViewport.h"
#include "Editor/public/EditorViewportClient.h"
#include "Runtime/Engine/Public/EngineGlobals.h"
#include "ThirdParty/imgui/imgui.h"

FEditorViewport::FEditorViewport()
    : ViewportClient(new FEditorViewportClient())
{
}

FEditorViewport::~FEditorViewport()
{
    delete ViewportClient;
    ViewportClient = nullptr;
}

void FEditorViewport::SetWorld(UWorld *InWorld)
{
    if (ViewportClient != nullptr)
    {
        ViewportClient->SetWorld(InWorld);
    }
}

bool FEditorViewport::OnKeyDown(const FKeyEvent &InKeyEvent)
{
    if (HandleImGuiKeyDown(InKeyEvent))
    {
        return true;
    }

    if (InKeyEvent.Key == EKey::W) CameraInput.MoveForward = 1.0f;
    else if (InKeyEvent.Key == EKey::S) CameraInput.MoveForward = -1.0f;
    else if (InKeyEvent.Key == EKey::A) CameraInput.MoveRight = -1.0f;
    else if (InKeyEvent.Key == EKey::D) CameraInput.MoveRight = 1.0f;
    else if (InKeyEvent.Key == EKey::E) CameraInput.MoveUpLocal = 1.0f;
    else if (InKeyEvent.Key == EKey::Q) CameraInput.MoveUpLocal = -1.0f;

    if (InKeyEvent.Key == EKey::LeftAlt || InKeyEvent.Key == EKey::RightAlt) bIsAltDown = true;
    if (InKeyEvent.Key == EKey::LeftShift || InKeyEvent.Key == EKey::RightShift) bIsShiftDown = true;
    if (InKeyEvent.Key == EKey::LeftControl || InKeyEvent.Key == EKey::RightControl) bIsControlDown = true;

    return true;
}

bool FEditorViewport::OnKeyUp(const FKeyEvent &InKeyEvent)
{
    if (InKeyEvent.Key == EKey::W || InKeyEvent.Key == EKey::S) CameraInput.MoveForward = 0.0f;
    else if (InKeyEvent.Key == EKey::A || InKeyEvent.Key == EKey::D) CameraInput.MoveRight = 0.0f;
    else if (InKeyEvent.Key == EKey::E || InKeyEvent.Key == EKey::Q) CameraInput.MoveUpLocal = 0.0f;

    if (InKeyEvent.Key == EKey::LeftAlt || InKeyEvent.Key == EKey::RightAlt) bIsAltDown = false;
    if (InKeyEvent.Key == EKey::LeftShift || InKeyEvent.Key == EKey::RightShift) bIsShiftDown = false;
    if (InKeyEvent.Key == EKey::LeftControl || InKeyEvent.Key == EKey::RightControl) bIsControlDown = false;

    return true;
}

bool FEditorViewport::OnMouseDown(const FPointerEvent &InMouseEvent)
{
    if (HandleImGuiMouseDown(InMouseEvent))
    {
        return true;
    }

    if (InMouseEvent.MouseButton == EKey::LeftMouseButton)
    {
        // TODO: Perform Picking check here
        // CurrentWorld->Pick(InMouseEvent.X, InMouseEvent.Y);

        CameraInput.ControlMode = EEditorCameraControlMode::Rotate;
    }
    else if (InMouseEvent.MouseButton == EKey::RightMouseButton)
    {
        CameraInput.ControlMode = EEditorCameraControlMode::Pan;
    }
    else if (InMouseEvent.MouseButton == EKey::MiddleMouseButton)
    {
        CameraInput.ControlMode = EEditorCameraControlMode::Zoom;
    }

    return true;
}

bool FEditorViewport::OnMouseUp(const FPointerEvent &InMouseEvent)
{
    CameraInput.ControlMode = EEditorCameraControlMode::None;
    return true;
}

bool FEditorViewport::OnMouseMove(const FPointerEvent &InMouseEvent)
{
    if (CameraInput.ControlMode != EEditorCameraControlMode::None)
    {
        if (CameraInput.ControlMode == EEditorCameraControlMode::Rotate)
        {
            CameraInput.YawDelta = (float)InMouseEvent.DeltaX;
            CameraInput.PitchDelta = -(float)InMouseEvent.DeltaY;
        }
        else if (CameraInput.ControlMode == EEditorCameraControlMode::Pan)
        {
            CameraInput.PanX = (float)InMouseEvent.DeltaX;
            CameraInput.PanY = (float)InMouseEvent.DeltaY;
        }
        else if (CameraInput.ControlMode == EEditorCameraControlMode::Zoom)
        {
            // "Foot Zoom" via MMB drag (inverted DeltaY for intuitive push/pull)
            CameraInput.Zoom = -(float)InMouseEvent.DeltaY * 0.1f;
        }
    }
    return true;
}

bool FEditorViewport::OnMouseWheel(const FMouseWheelEvent &InWheelEvent)
{
    CameraInput.Zoom = InWheelEvent.WheelDelta;
    return true;
}

bool FEditorViewport::OnWindowResized(int32 InWidth, int32 InHeight)
{
    if (GRenderer != nullptr)
    {
        GRenderer->OnWindowResized(InWidth, InHeight);
    }
    return true;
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
    if (ImGui::GetIO().WantCaptureKeyboard)
    {
        return true;
    }

    (void)InKeyEvent;
    return false;
}

bool FEditorViewport::HandleImGuiMouseDown(const FPointerEvent &InMouseEvent)
{
    if (ImGui::GetIO().WantCaptureMouse)
    {
        return true;
    }

    (void)InMouseEvent;
    return false;
}

bool FEditorViewport::HandleViewportCameraInput(const FPointerEvent &InMouseEvent) { return false; }