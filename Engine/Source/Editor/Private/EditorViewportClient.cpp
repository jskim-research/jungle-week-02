#include "EditorViewportClient.h"
#include "Editor/public/Camera/EditorViewportCameraTransform.h"
#include "Input/InputEvent.h"
#include "Runtime/Core/Public/HAL/Platform.h"
#include "Runtime/Core/Public/Math/CameraMath.h"
#include "Runtime/Core/Public/Math/Matrix.h"
#include "Runtime/Core/Public/Math/Vector.h"
#include "Runtime/Core/Public/Math/Rotator.h"
#include "Runtime/Engine/Public/EngineGlobals.h"
#include "Runtime/Engine/Public/Engine/World.h"
#include "Runtime/Core/CoreGlobals.h"
#include "Runtime/Core/Public/Logging/LogMacros.h"
#include "Runtime/Engine/Public/Components/PrimitiveComponent.h"
#include <algorithm>
#include <cmath>

namespace
{
    float ClampFloat(float InValue, float InMinValue, float InMaxValue)
    {
        return (InValue < InMinValue) ? InMinValue : (InValue > InMaxValue ? InMaxValue : InValue);
    }

    FRotator MakeRotator(float InYawDegrees, float InPitchDegrees, float InRollDegrees)
    {
        FRotator Result;
        Result.Yaw = InYawDegrees;
        Result.Pitch = InPitchDegrees;
        Result.Roll = InRollDegrees;
        return Result;
    }

    void SetDigitalAxis(float &InOutAxis, EInputEvent Event, float PositiveValue)
    {
        switch (Event)
        {
        case EInputEvent::Pressed:
        case EInputEvent::Repeat:
            InOutAxis = PositiveValue;
            break;

        case EInputEvent::Released:
            if ((PositiveValue > 0.0f && InOutAxis > 0.0f) || (PositiveValue < 0.0f && InOutAxis < 0.0f))
            {
                InOutAxis = 0.0f;
            }
            break;

        default:
            break;
        }
    }

    constexpr int32 ClickThresholdPixels = 4;
} // namespace

FEditorViewportClient::FEditorViewportClient()
{
    CameraTransform.SetLocation(FVector(-100.0f, 0.0f, 0.0f));
    CameraTransform.SetRotation(MakeRotator(0.0f, 0.0f, 0.0f));
}

FEditorViewportClient::FEditorViewportClient(const FEditorCameraControllerConfig &InConfig)
    : Config(InConfig)
{
    CameraTransform.SetLocation(FVector(-100.0f, 0.0f, 0.0f));
    CameraTransform.SetRotation(MakeRotator(0.0f, 0.0f, 0.0f));
}

bool FEditorViewportClient::InputKey(EKey Key, EInputEvent Event)
{
    switch (Key)
    {
    case EKey::W:
        SetDigitalAxis(Input.MoveForward, Event, +1.0f);
        return true;

    case EKey::S:
        SetDigitalAxis(Input.MoveForward, Event, -1.0f);
        return true;

    case EKey::D:
        SetDigitalAxis(Input.MoveRight, Event, +1.0f);
        return true;

    case EKey::A:
        SetDigitalAxis(Input.MoveRight, Event, -1.0f);
        return true;

    case EKey::E:
        SetDigitalAxis(Input.MoveUpWorld, Event, +1.0f);
        return true;

    case EKey::Q:
        SetDigitalAxis(Input.MoveUpWorld, Event, -1.0f);
        return true;

    case EKey::RightMouseButton:
        if (Event == EInputEvent::Pressed || Event == EInputEvent::DoubleClick)
        {
            bRightMouseDown = true;
        }
        else if (Event == EInputEvent::Released)
        {
            bRightMouseDown = false;
        }
        return true;

    case EKey::MiddleMouseButton:
        if (Event == EInputEvent::Pressed || Event == EInputEvent::DoubleClick)
        {
            bMiddleMouseDown = true;
        }
        else if (Event == EInputEvent::Released)
        {
            bMiddleMouseDown = false;
        }
        return true;

    case EKey::LeftMouseButton:
        if (Event == EInputEvent::Pressed || Event == EInputEvent::DoubleClick)
        {
            bLeftMouseDown = true;
            LeftPressX = LastMouseX;
            LeftPressY = LastMouseY;
            bLeftDragged = false;
            bPendingLeftClickRelease = false;
        }
        else if (Event == EInputEvent::Released)
        {
            if (bLeftMouseDown && !bLeftDragged)
            {
                bPendingLeftClickRelease = true;
            }
            bLeftMouseDown = false;
        }
        return true;

    default:
        break;
    }

    return false;
}

bool FEditorViewportClient::InputAxis(EKey Key, float Delta)
{
    if (Key == EKey::MouseWheelAxis)
    {
        Input.Zoom += Delta;
        return true;
    }

    return false;
}

bool FEditorViewportClient::MouseMove(int32 X, int32 Y)
{
    LastMouseX = X;
    LastMouseY = Y;

    if (bLeftMouseDown)
    {
        const int32 DeltaFromPressX = X - LeftPressX;
        const int32 DeltaFromPressY = Y - LeftPressY;

        if (std::abs(DeltaFromPressX) > ClickThresholdPixels || std::abs(DeltaFromPressY) > ClickThresholdPixels)
        {
            bLeftDragged = true;
        }
    }

    return bLeftMouseDown || bRightMouseDown || bMiddleMouseDown;
}

bool FEditorViewportClient::CapturedMouseMove(int32 DeltaX, int32 DeltaY)
{
    if (bRightMouseDown)
    {
        Input.ControlMode = EEditorCameraControlMode::Rotate;
        // TurnSpeed(0.1f)를 직접 곱하기보다 마우스 델타 그대로 보존하여 UpdateRotation의 가중치로 사용
        Input.YawDelta += static_cast<float>(DeltaX);
        Input.PitchDelta += static_cast<float>(-DeltaY);
        return true;
    }

    if (bMiddleMouseDown)
    {
        Input.ControlMode = EEditorCameraControlMode::Pan;
        Input.PanX += static_cast<float>(DeltaX);
        Input.PanY += static_cast<float>(DeltaY);
        return true;
    }

    return false;
}

void FEditorViewportClient::SetCameraLocation(const FVector &InLocation)
{
    CameraTransform.SetLocation(InLocation);
    ResetVelocity();
}

FVector FEditorViewportClient::GetCameraLocation() const { return CameraTransform.GetLocation(); }

void FEditorViewportClient::SetCameraRotation(float InYawDegrees, float InPitchDegrees,
                                              float InRollDegrees)
{
    FRotator Rotation = MakeRotator(InYawDegrees, ClampFloat(InPitchDegrees, -89.0f, 89.0f), InRollDegrees);

    CameraTransform.SetRotation(Rotation);
    ResetVelocity();
}

void FEditorViewportClient::GetCameraRotation(float &OutYawDegrees, float &OutPitchDegrees,
                                              float &OutRollDegrees) const
{
    const FRotator &Rotation = CameraTransform.GetRotation();
    OutYawDegrees = Rotation.Yaw;
    OutPitchDegrees = Rotation.Pitch;
    OutRollDegrees = Rotation.Roll;
}

void FEditorViewportClient::SetCameraFov(float InVerticalFovDegrees)
{
    ViewState.VerticalFovDegrees = ClampFloat(InVerticalFovDegrees, 5.0f, 170.0f);
}

float FEditorViewportClient::GetCameraFov() const { return ViewState.VerticalFovDegrees; }

void FEditorViewportClient::SetScreenView(FSceneView *InScreenView) { ScreenView = InScreenView; }

void FEditorViewportClient::Draw(float InViewportWidth, float InViewportHeight)
{
    if (ScreenView == nullptr)
    {
        return;
    }

    const FEditorComputedView ComputedView =
        FViewportViewBuilder::Build(CameraTransform, ViewState, InViewportWidth, InViewportHeight);

    ScreenView->SetComputedView(ComputedView);
}

void FEditorViewportClient::SetWorld(UWorld *InWorld) { World = InWorld; }

void FEditorViewportClient::Update(float InDeltaTime)
{
    UpdateInternal(CameraTransform, ViewState, Input, InDeltaTime);

    if (FRendererModule *Renderer = GetRenderer())
    {
        uint32 PickId = 0;
        if (Renderer->TryConsumePickResult(PickId))
        {
            UE_LOG(LogEditor, Log, "Pick Result: PickId=%u", PickId);

            SelectedActor = nullptr;
            SelectedComponent = nullptr;

            if (PickId > 0 && World)
            {
                SelectedComponent = World->FindComponentByPickId(PickId);
                if (SelectedComponent)
                {
                    SelectedActor = SelectedComponent->GetOwner();
                    if (SelectedActor)
                    {
                        UE_LOG(LogEditor, Log, "Selected Actor UUID: %u, Address: %p",
                               SelectedActor->UUID, SelectedActor);
                    }
                }
                else
                {
                    UE_LOG(LogEditor, Warning, "PickId %u not found in world components", PickId);
                }
            }
            else
            {
                UE_LOG(LogEditor, Log, "No object picked (Background)");
            }
        }
    }

    Input.YawDelta = 0.0f;
    Input.PitchDelta = 0.0f;
    Input.RollDelta = 0.0f;
    Input.Zoom = 0.0f;
    Input.PanX = 0.0f;
    Input.PanY = 0.0f;
    Input.ControlMode = EEditorCameraControlMode::None;
}

void FEditorViewportClient::UpdateInternal(FViewportCameraTransform &InOutCameraTransform,
                                           FEditorViewportViewState &InOutViewState,
                                           const FEditorCameraInput &InInput, float InDeltaTime)
{
    UpdateRotation(InOutCameraTransform, InInput, InDeltaTime);
    UpdateFreeMove(InOutCameraTransform, InInput, InDeltaTime);
    UpdatePan(InOutCameraTransform, InOutViewState, InInput, InDeltaTime);
    UpdateZoom(InOutCameraTransform, InOutViewState, InInput, InDeltaTime);
}

void FEditorViewportClient::ResetVelocity()
{
    LinearVelocity = FVector(0.0f, 0.0f, 0.0f);
    FovVelocity = 0.0f;
}

void FEditorViewportClient::UpdateRotation(FViewportCameraTransform &InOutCameraTransform,
                                           const FEditorCameraInput &InInput, float InDeltaTime)
{
    (void)InDeltaTime;

    if (InInput.ControlMode != EEditorCameraControlMode::Rotate)
    {
        return;
    }

    FRotator Rotation = InOutCameraTransform.GetRotation();

    // Config의 RotationSpeed를 사용하여 일관되게 처리
    Rotation.Yaw += InInput.YawDelta * Config.RotationSpeed;
    Rotation.Pitch += InInput.PitchDelta * Config.RotationSpeed;
    Rotation.Pitch = ClampFloat(Rotation.Pitch, Config.MinPitchDegrees, Config.MaxPitchDegrees);
    Rotation.Roll = 0.0f;

    InOutCameraTransform.SetRotation(Rotation);
}

void FEditorViewportClient::UpdateFreeMove(FViewportCameraTransform &InOutCameraTransform,
                                           const FEditorCameraInput &InInput, float InDeltaTime)
{
    FVector Acceleration(0.0f, 0.0f, 0.0f);
    Acceleration += FCameraMath::GetForward(InOutCameraTransform) * InInput.MoveForward;
    Acceleration += FCameraMath::GetRight(InOutCameraTransform) * InInput.MoveRight;
    Acceleration += FCameraMath::GetUp(InOutCameraTransform) * InInput.MoveUpLocal;
    Acceleration += FVector(0.0f, 0.0f, 1.0f) * InInput.MoveUpWorld;

    LinearVelocity += Acceleration * Config.TranslationAcceleration * InDeltaTime;

    const float DampingScale = (std::max)(0.0f, 1.0f - (Config.TranslationDamping * InDeltaTime));
    LinearVelocity *= DampingScale;

    FVector Location = InOutCameraTransform.GetLocation();
    Location += LinearVelocity * InDeltaTime;
    InOutCameraTransform.SetLocation(Location);
}

void FEditorViewportClient::UpdatePan(FViewportCameraTransform &InOutCameraTransform,
                                      const FEditorViewportViewState &InViewState,
                                      const FEditorCameraInput &InInput, float InDeltaTime)
{
    (void)InViewState;
    (void)InDeltaTime;

    if (InInput.ControlMode != EEditorCameraControlMode::Pan)
    {
        return;
    }

    const float PanScale = Config.PanSpeed;
    const FVector RightOffset = FCameraMath::GetRight(InOutCameraTransform) * (-InInput.PanX * PanScale);
    const FVector UpOffset = FCameraMath::GetUp(InOutCameraTransform) * (InInput.PanY * PanScale);
    const FVector Delta = RightOffset + UpOffset;

    FVector Location = InOutCameraTransform.GetLocation();
    Location += Delta;
    InOutCameraTransform.SetLocation(Location);
}

void FEditorViewportClient::UpdateZoom(FViewportCameraTransform &InOutCameraTransform,
                                       FEditorViewportViewState &InOutViewState,
                                       const FEditorCameraInput &InInput, float InDeltaTime)
{
    if (std::abs(InInput.Zoom) <= 0.001f)
    {
        return;
    }

    if (InOutViewState.ProjectionMode == EEditorProjectionMode::Perspective)
    {
        const float ZoomDistance = InInput.Zoom * Config.ZoomSpeed * Config.ZoomTranslationScale * InDeltaTime;

        FVector Location = InOutCameraTransform.GetLocation();
        Location += FCameraMath::GetForward(InOutCameraTransform) * ZoomDistance;
        InOutCameraTransform.SetLocation(Location);
    }
    else
    {
        InOutViewState.OrthoWidth =
            ClampFloat(InOutViewState.OrthoWidth - (InInput.Zoom * Config.ZoomSpeed * InDeltaTime), 1.0f, 1000000.0f);
    }
}

float FEditorViewportClient::Clamp(float InValue, float InMinValue, float InMaxValue)
{
    return ClampFloat(InValue, InMinValue, InMaxValue);
}

void FEditorViewportClient::ProcessClick(int32 X, int32 Y)
{
    bPendingLeftClickRelease = false;

    UE_LOG(LogEditor, Log, "Pick Request: Mouse (%d, %d)", X, Y);

    if (FRendererModule *Renderer = GetRenderer())
    {
        Renderer->RequestPick(X, Y);
    }
    else
    {
        UE_LOG(LogEditor, Warning, "Pick Request failed: Renderer is null");
    }
}

//void FEditorViewportClient::ProcessClick(int32 X, int32 Y)
//{
//    bPendingLeftClickRelease = false;
//    SelectedActor = nullptr;
//    SelectedComponent = nullptr;
//
//    FRendererModule* Renderer = GetRenderer();
//    if (Renderer)
//    {
//        Renderer->RenderPickingPass();
//        uint32 PickId = Renderer->ReadPickingId(X, Y);
//
//        UE_LOG(LogEditor, Log, "Mouse Click at (%d, %d), PickId: %u", X, Y, PickId);
//
//        if (PickId > 0 && World)
//        {
//            SelectedComponent = World->FindComponentByPickId(PickId);
//            if (SelectedComponent)
//            {
//                SelectedActor = SelectedComponent->GetOwner();
//                if (SelectedActor)
//                {
//                    UE_LOG(LogEditor, Log, "Selected Actor UUID: %u, Address: %p", SelectedActor->UUID, SelectedActor);
//                }
//            }
//        }
//        else if (PickId == 0)
//        {
//            UE_LOG(LogEditor, Log, "No object picked (Background)");
//        }
//    }
//}

bool FEditorViewportClient::IsClickRelease(int32 X, int32 Y) const
{
    if (!bPendingLeftClickRelease)
        return false;

    // 클릭 시점과 릴리즈 시점의 위치가 멀면 클릭으로 인정하지 않음
    const int32 DeltaX = X - LeftPressX;
    const int32 DeltaY = Y - LeftPressY;

    return (std::abs(DeltaX) <= ClickThresholdPixels && std::abs(DeltaY) <= ClickThresholdPixels);
}
