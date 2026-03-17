#include "EditorViewportClient.h"
#include "EngineGlobals.h"
#include "GameFramework/Actor.h"
#include "Logging/LogMacros.h"
#include "Math/Matrix.h"
#include "RendererModule.h"
#include "Runtime/Core/CoreGlobals.h"
#include "Runtime/CoreEngine/Public/Components/PrimitiveComponent.h"
#include "Runtime/CoreEngine/Public/Engine/World.h"
#include "SceneView.h"
#include <algorithm>
#include <cmath>

namespace
{
    constexpr int32 ClickThresholdPixels = 4;
    constexpr float Pi = 3.14159265358979323846f;

    float DegToRad(float InDegrees) { return InDegrees * Pi / 180.0f; }

    float ClampFloat(float InValue, float InMinValue, float InMaxValue)
    {
        return (InValue < InMinValue) ? InMinValue : (InValue > InMaxValue ? InMaxValue : InValue);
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
            if ((PositiveValue > 0.0f && InOutAxis > 0.0f) ||
                (PositiveValue < 0.0f && InOutAxis < 0.0f))
            {
                InOutAxis = 0.0f;
            }
            break;

        default:
            break;
        }
    }

    FVector GetForwardVector(const FViewportCameraTransform &InCameraTransform)
    {
        const FRotator &Rotation = InCameraTransform.GetRotation();
        const float     YawRad = DegToRad(Rotation.Yaw);
        const float     PitchRad = DegToRad(Rotation.Pitch);

        const float CY = std::cos(YawRad);
        const float SY = std::sin(YawRad);
        const float CP = std::cos(PitchRad);
        const float SP = std::sin(PitchRad);

        FVector Forward(CP * CY, CP * SY, SP);
        Forward.Normalize();
        return Forward;
    }

    FVector GetRightVector(const FViewportCameraTransform &InCameraTransform)
    {
        const FVector WorldUp(0.0f, 0.0f, 1.0f);
        const FVector Forward = GetForwardVector(InCameraTransform);

        FVector Right = WorldUp.Cross(Forward);
        if (Right.LengthSquare() <= 0.000001f)
        {
            Right = FVector(0.0f, 1.0f, 0.0f);
        }

        Right.Normalize();
        return Right;
    }

    FVector GetUpVector(const FViewportCameraTransform &InCameraTransform)
    {
        const FVector Forward = GetForwardVector(InCameraTransform);
        const FVector Right = GetRightVector(InCameraTransform);

        FVector Up = Forward.Cross(Right);
        if (Up.LengthSquare() <= 0.000001f)
        {
            Up = FVector(0.0f, 0.0f, 1.0f);
        }

        Up.Normalize();
        return Up;
    }
} // namespace

void FEditorViewportClient::SetCameraLocation(const FVector &InLocation)
{
    CameraTransform.SetLocation(InLocation);
    ResetVelocity();
}

void FEditorViewportClient::SetCameraRotation(const FRotator &InRotation)
{
    FRotator Rotation = InRotation;
    Rotation.Pitch = Clamp(Rotation.Pitch, Config.MinPitchDegrees, Config.MaxPitchDegrees);
    CameraTransform.SetRotation(Rotation);
    ResetVelocity();
}

void FEditorViewportClient::SetCameraRotation(float InYawDegrees, float InPitchDegrees,
                                              float InRollDegrees)
{
    FRotator Rotation;
    Rotation.Yaw = InYawDegrees;
    Rotation.Pitch = Clamp(InPitchDegrees, Config.MinPitchDegrees, Config.MaxPitchDegrees);
    Rotation.Roll = InRollDegrees;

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
    ViewState.VerticalFovDegrees = Clamp(InVerticalFovDegrees, 5.0f, 170.0f);
}

void FEditorViewportClient::SetProjectionMode(EEditorProjectionMode InProjectionMode)
{
    ViewState.ProjectionMode = InProjectionMode;
}

float FEditorViewportClient::GetCameraFov() const { return ViewState.VerticalFovDegrees; }

void FEditorViewportClient::SetSelectedActor(AActor *InActor)
{
    SelectedActor = InActor;
    UpdateGizmoFromSelection();
}

void FEditorViewportClient::UpdateGizmoFromSelection()
{
    if (SelectedActor == nullptr)
    {
        GizmoState.bVisible = false;
        GizmoState.Origin = FVector(0.0f, 0.0f, 0.0f);
        GizmoState.Rotation = FRotator(0.0f, 0.0f, 0.0f);
        return;
    }

    if (World != nullptr)
    {
        bool bFound = false;
        for (AActor *Actor : World->GetActors())
        {
            if (Actor == SelectedActor)
            {
                bFound = true;
                break;
            }
        }

        if (!bFound)
        {
            SelectedActor = nullptr;
            GizmoState.bVisible = false;
            GizmoState.Origin = FVector(0.0f, 0.0f, 0.0f);
            GizmoState.Rotation = FRotator(0.0f, 0.0f, 0.0f);
            return;
        }
    }

    GizmoState.bVisible = bShowGizmo;
    GizmoState.Origin = SelectedActor->GetActorLocation();
    GizmoState.Rotation = SelectedActor->GetActorRotation();
}

bool FEditorViewportClient::InputKey(EKey Key, EInputEvent Event)
{
    switch (Key)
    {
    case EKey::W:
        SetDigitalAxis(Input.MoveForward, Event, +1.0f);
        break;

    case EKey::S:
        SetDigitalAxis(Input.MoveForward, Event, -1.0f);
        break;

    case EKey::D:
        SetDigitalAxis(Input.MoveRight, Event, +1.0f);
        break;

    case EKey::A:
        SetDigitalAxis(Input.MoveRight, Event, -1.0f);
        break;

    case EKey::E:
        SetDigitalAxis(Input.MoveUpWorld, Event, +1.0f);
        break;

    case EKey::Q:
        SetDigitalAxis(Input.MoveUpWorld, Event, -1.0f);
        break;

    case EKey::RightMouseButton:
        if (Event == EInputEvent::Pressed || Event == EInputEvent::DoubleClick)
        {
            bRightMouseDown = true;
        }
        else if (Event == EInputEvent::Released)
        {
            bRightMouseDown = false;
        }
        break;

    case EKey::MiddleMouseButton:
        if (Event == EInputEvent::Pressed || Event == EInputEvent::DoubleClick)
        {
            bMiddleMouseDown = true;
        }
        else if (Event == EInputEvent::Released)
        {
            bMiddleMouseDown = false;
        }
        break;

    case EKey::LeftMouseButton:
        if (Event == EInputEvent::Pressed || Event == EInputEvent::DoubleClick)
        {
            bLeftMouseDown = true;
            MouseDownX = LastMouseX;
            MouseDownY = LastMouseY;
        }
        else if (Event == EInputEvent::Released)
        {
            bLeftMouseDown = false;
        }
        break;

    default:
        return false;
    }
    return true;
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
    return bLeftMouseDown || bRightMouseDown || bMiddleMouseDown;
}

bool FEditorViewportClient::CapturedMouseMove(int32 DeltaX, int32 DeltaY)
{
    if (bRightMouseDown)
    {
        Input.ControlMode = EEditorCameraControlMode::Rotate;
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

void FEditorViewportClient::ProcessClick(int32 X, int32 Y)
{
    UE_LOG(LogEditor, Log, "Pick Request: Mouse (%d, %d)", X, Y);

    if (GRenderer)
    {
        GRenderer->RequestPick(SceneView, X, Y);
    }
    else
    {
        UE_LOG(LogEditor, Warning, "Pick Request failed: Renderer is null");
    }
}

EPointerReleaseType FEditorViewportClient::GetReleaseType(int32 X, int32 Y) const
{
    const int32 DX = X - MouseDownX;
    const int32 DY = Y - MouseDownY;
    const int32 DistSq = DX * DX + DY * DY;
    const int32 ThresholdSq = ClickThresholdPixels * ClickThresholdPixels;

    return (DistSq <= ThresholdSq) ? EPointerReleaseType::Click : EPointerReleaseType::Drag;
}

void FEditorViewportClient::Tick(float DeltaTime)
{
    UpdateCamera(DeltaTime);

    if (GRenderer)
    {
        uint32 PickId = 0;
        if (GRenderer->TryConsumePickResult(PickId))
        {
            UE_LOG(LogEditor, Log, "Pick Result Received: PickId=%u", PickId);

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
                        UE_LOG(LogEditor, Log, "Successfully Picked Actor! [UUID: %u] [Address: %p]",
                               SelectedActor->UUID, SelectedActor);
                    }
                }
                else
                {
                    UE_LOG(LogEditor, Warning, "PickId %u received, but component not found in World map", PickId);
                }
            }
            else
            {
                UE_LOG(LogEditor, Log, "No object picked (Background/Sky)");
            }
        }
    }

    UpdateGizmoFromSelection();

    const FVector &L = CameraTransform.GetLocation();
    Input.ResetFrameInput();
}

void FEditorViewportClient::UpdateCamera(float InDeltaTime)
{
    UpdateRotation(InDeltaTime);
    UpdateFreeMove(InDeltaTime);
    UpdatePan(InDeltaTime);
    UpdateZoom(InDeltaTime);
}

void FEditorViewportClient::ResetVelocity()
{
    LinearVelocity = FVector(0.0f, 0.0f, 0.0f);
    FovVelocity = 0.0f;
}

void FEditorViewportClient::UpdateRotation(float InDeltaTime)
{
    (void)InDeltaTime;

    if (Input.ControlMode != EEditorCameraControlMode::Rotate)
    {
        return;
    }

    FRotator Rotation = CameraTransform.GetRotation();

    Rotation.Yaw += Input.YawDelta * Config.RotationSpeed;
    Rotation.Pitch += Input.PitchDelta * Config.RotationSpeed;
    Rotation.Pitch = ClampFloat(Rotation.Pitch, Config.MinPitchDegrees, Config.MaxPitchDegrees);
    Rotation.Roll = 0.0f;

    CameraTransform.SetRotation(Rotation);
}

void FEditorViewportClient::UpdateFreeMove(float InDeltaTime)
{
    const FVector Forward = GetForwardVector(CameraTransform);
    const FVector Right = GetRightVector(CameraTransform);
    const FVector UpLocal = GetUpVector(CameraTransform);
    const FVector UpWorld(0.0f, 0.0f, 1.0f);

    FVector Acceleration(0.0f, 0.0f, 0.0f);
    Acceleration += Forward * Input.MoveForward;
    Acceleration += Right * Input.MoveRight;
    Acceleration += UpLocal * Input.MoveUpLocal;
    Acceleration += UpWorld * Input.MoveUpWorld;


    const FVector DeltaVelocity = Acceleration * Config.TranslationAcceleration * InDeltaTime;
    LinearVelocity += DeltaVelocity;

    const float DampingScale = (std::max)(0.0f, 1.0f - (Config.TranslationDamping * InDeltaTime));
    LinearVelocity *= DampingScale;

    FVector       Location = CameraTransform.GetLocation();
    const FVector DeltaLocation = LinearVelocity * InDeltaTime;
    Location += DeltaLocation;
    CameraTransform.SetLocation(Location);

}

void FEditorViewportClient::UpdatePan(float InDeltaTime)
{
    (void)InDeltaTime;

    if (Input.ControlMode != EEditorCameraControlMode::Pan)
    {
        return;
    }

    const float   PanScale = Config.PanSpeed;
    const FVector RightOffset = GetRightVector(CameraTransform) * (-Input.PanX * PanScale);
    const FVector UpOffset = GetUpVector(CameraTransform) * (Input.PanY * PanScale);

    FVector Location = CameraTransform.GetLocation();
    Location += RightOffset + UpOffset;
    CameraTransform.SetLocation(Location);
}

void FEditorViewportClient::UpdateZoom(float InDeltaTime)
{
    if (std::abs(Input.Zoom) <= 0.001f)
    {
        return;
    }

    if (ViewState.ProjectionMode == EEditorProjectionMode::Perspective)
    {
        const float ZoomDistance =
            Input.Zoom * Config.ZoomSpeed * Config.ZoomTranslationScale * InDeltaTime;

        FVector Location = CameraTransform.GetLocation();
        Location += GetForwardVector(CameraTransform) * ZoomDistance;
        CameraTransform.SetLocation(Location);
    }
    else
    {
        ViewState.OrthoWidth = ClampFloat(
            ViewState.OrthoWidth - (Input.Zoom * Config.ZoomSpeed * InDeltaTime), 1.0f, 1000000.0f);
    }
}

float FEditorViewportClient::Clamp(float InValue, float InMinValue, float InMaxValue)
{
    return ClampFloat(InValue, InMinValue, InMaxValue);
}

FEditorComputedView
FEditorViewportClient::BuildComputedView(const FViewportCameraTransform &InCameraTransform,
                                         const FEditorViewportViewState &InViewState,
                                         float InViewportWidth, float InViewportHeight)
{
    FEditorComputedView Result;

    Result.ViewWidth = InViewportWidth;
    Result.ViewHeight = InViewportHeight;

    const float SafeWidth = (InViewportWidth > 0.0f) ? InViewportWidth : 1.0f;
    const float SafeHeight = (InViewportHeight > 0.0f) ? InViewportHeight : 1.0f;
    const float AspectRatio = SafeWidth / SafeHeight;

    const FVector Eye = InCameraTransform.GetLocation();
    const FVector Forward = GetForwardVector(InCameraTransform);
    const FVector Right = GetRightVector(InCameraTransform);
    const FVector Up = GetUpVector(InCameraTransform);

    Result.EyePosition = Eye;

    Result.ViewMatrix =
        FMatrix(Right.X, Right.Y, Right.Z, -Right.Dot(Eye), Up.X, Up.Y, Up.Z, -Up.Dot(Eye),
                Forward.X, Forward.Y, Forward.Z, -Forward.Dot(Eye), 0.0f, 0.0f, 0.0f, 1.0f);

    if (InViewState.ProjectionMode == EEditorProjectionMode::Perspective)
    {
        const float HalfFovRad = DegToRad(InViewState.VerticalFovDegrees) * 0.5f;
        const float TanHalfFov = std::tan(HalfFovRad);

        const float m00 = 1.0f / (AspectRatio * TanHalfFov);
        const float m11 = 1.0f / TanHalfFov;
        const float m22 = InViewState.FarPlane / (InViewState.FarPlane - InViewState.NearPlane);
        const float m23 = -(InViewState.FarPlane * InViewState.NearPlane) /
                          (InViewState.FarPlane - InViewState.NearPlane);
        const float m32 = 1.0f;

        Result.ProjectionMatrix = FMatrix(m00, 0.0f, 0.0f, 0.0f, 0.0f, m11, 0.0f, 0.0f, 0.0f, 0.0f,
                                          m22, m23, 0.0f, 0.0f, m32, 0.0f);
    }
    else
    {
        const float OrthoHeight = InViewState.OrthoWidth / AspectRatio;
        const float m00 = 2.0f / InViewState.OrthoWidth;
        const float m11 = 2.0f / OrthoHeight;
        const float m22 = 1.0f / (InViewState.FarPlane - InViewState.NearPlane);
        const float m23 = -InViewState.NearPlane / (InViewState.FarPlane - InViewState.NearPlane);

        Result.ProjectionMatrix = FMatrix(m00, 0.0f, 0.0f, 0.0f, 0.0f, m11, 0.0f, 0.0f, 0.0f, 0.0f,
                                          m22, m23, 0.0f, 0.0f, 0.0f, 1.0f);
    }

    return Result;
}

void FEditorViewportClient::Draw(float Width, float Height)
{
    if (SceneView == nullptr || GRenderer == nullptr)
    {
        return;
    }

    const FEditorComputedView ComputedView =
        BuildComputedView(CameraTransform, ViewState, Width, Height);

    SceneView->SetComputedView(ComputedView);

    GRenderer->RenderWorld(SceneView);

    FEditorOverlayRenderer &OverlayRenderer = GRenderer->GetEditorOverlayRenderer();

    if (bShowGrid)
    {
        OverlayRenderer.DrawGrid(*SceneView, 2000.0f, 100.0f);
    }

    if (bShowAxes)
    {
        OverlayRenderer.DrawWorldAxes(*SceneView, 120.0f);
    }

    if (bShowGizmo && GizmoState.bVisible)
    {
        OverlayRenderer.DrawTransformGizmo(*SceneView, GizmoState);
    }
}

void FEditorViewportClient::ResetInputState()
{
    Input = FEditorCameraInput();
    ResetVelocity();

    bLeftMouseDown = false;
    bRightMouseDown = false;
    bMiddleMouseDown = false;
}