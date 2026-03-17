#include "EditorViewportClient.h"
#include "EngineGlobals.h"
#include "GameFramework/Actor.h"
#include "Logging/LogMacros.h"
#include "Math/MathConstants.h"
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

    float DegToRad(float InDegrees) { return InDegrees * Math::Pi / 180.0f; }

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

    /**
     * Computes the normalized forward direction from the camera rotation.
     *
     * \param InCameraTransform Camera transform that provides the view rotation.
     * \return Normalized forward vector.
     */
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

    /**
     * Computes the normalized right direction from the camera orientation.
     *
     * \param InCameraTransform Camera transform used to derive the basis.
     * \return Normalized right vector.
     */
    FVector GetRightVector(const FViewportCameraTransform &InCameraTransform)
    {
        const FVector WorldUp(0.0f, 1.0f, 0.0f);
        const FVector Forward = GetForwardVector(InCameraTransform);

        FVector Right = WorldUp.Cross(Forward);
        if (Right.LengthSquare() <= 0.000001f)
        {
            Right = FVector(0.0f, 1.0f, 0.0f);
        }

        Right.Normalize();
        return Right;
    }

    /**
     * Computes the normalized up direction from the camera basis.
     *
     * \param InCameraTransform Camera transform used to derive the basis.
     * \return Normalized up vector.
     */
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

    FVector GetAxisDirection(EGizmoAxis InAxis)
    {
        switch (InAxis)
        {
        case EGizmoAxis::X:
            return FVector(-1.0f, 0.0f, 0.0f);
        case EGizmoAxis::Y:
            return FVector(0.0f, 1.0f, 0.0f);
        case EGizmoAxis::Z:
            return FVector(0.0f, 0.0f, -1.0f);
        default:
            return FVector::Zero;
        }
    }

    FVector4 TransformPoint(const FVector4 &InPoint, const FMatrix &InMatrix)
    {
        return FVector4(InPoint.X * InMatrix.M[0][0] + InPoint.Y * InMatrix.M[1][0] +
                            InPoint.Z * InMatrix.M[2][0] + InPoint.W * InMatrix.M[3][0],
                        InPoint.X * InMatrix.M[0][1] + InPoint.Y * InMatrix.M[1][1] +
                            InPoint.Z * InMatrix.M[2][1] + InPoint.W * InMatrix.M[3][1],
                        InPoint.X * InMatrix.M[0][2] + InPoint.Y * InMatrix.M[1][2] +
                            InPoint.Z * InMatrix.M[2][2] + InPoint.W * InMatrix.M[3][2],
                        InPoint.X * InMatrix.M[0][3] + InPoint.Y * InMatrix.M[1][3] +
                            InPoint.Z * InMatrix.M[2][3] + InPoint.W * InMatrix.M[3][3]);
    }

    bool ProjectToScreen(const FSceneView &InSceneView, const FVector &InWorld, float &OutX,
                         float &OutY)
    {
        const float ViewWidth = InSceneView.GetCameraWidth();
        const float ViewHeight = InSceneView.GetCameraHeight();
        if (ViewWidth <= 1.0f || ViewHeight <= 1.0f)
        {
            return false;
        }

        const FMatrix  VP = InSceneView.GetCameraMatrix() * InSceneView.GetProjectionMatrix();
        const FVector4 Clip = TransformPoint(FVector4(InWorld, 1.0f), VP);
        if (std::abs(Clip.W) <= 0.000001f)
        {
            return false;
        }

        const float InvW = 1.0f / Clip.W;
        const float NdcX = Clip.X * InvW;
        const float NdcY = Clip.Y * InvW;

        OutX = (NdcX * 0.5f + 0.5f) * ViewWidth;
        OutY = (1.0f - (NdcY * 0.5f + 0.5f)) * ViewHeight;
        return true;
    }

    float ComputeStableWorldUnitsPerPixel(const FSceneView &InSceneView, const FVector &InOrigin,
                                          const FVector &InAxisDir)
    {
        constexpr float SampleWorldDistance = 100.0f;
        constexpr float MinScreenSamplePixels = 12.0f;
        constexpr float MinWorldUnitsPerPixel = 0.05f;
        constexpr float MaxWorldUnitsPerPixel = 8.0f;

        float OriginScreenX = 0.0f;
        float OriginScreenY = 0.0f;
        float AxisEndScreenX = 0.0f;
        float AxisEndScreenY = 0.0f;

        if (!ProjectToScreen(InSceneView, InOrigin, OriginScreenX, OriginScreenY) ||
            !ProjectToScreen(InSceneView, InOrigin + InAxisDir * SampleWorldDistance,
                             AxisEndScreenX, AxisEndScreenY))
        {
            return 1.0f;
        }

        const float ScreenDx = AxisEndScreenX - OriginScreenX;
        const float ScreenDy = AxisEndScreenY - OriginScreenY;
        const float ScreenLen = std::sqrt(ScreenDx * ScreenDx + ScreenDy * ScreenDy);

        const float SafeScreenLen = (std::max)(ScreenLen, MinScreenSamplePixels);
        const float WorldUnitsPerPixel = SampleWorldDistance / SafeScreenLen;
        return ClampFloat(WorldUnitsPerPixel, MinWorldUnitsPerPixel, MaxWorldUnitsPerPixel);
    }
} // namespace

namespace
{
    constexpr uint32 GizmoPickMask = 0x80000000u;
    constexpr uint32 GizmoModeShift = 8u;
    constexpr uint32 GizmoAxisMask = 0xFFu;

    uint32 MakeGizmoPickId(EGizmoMode InMode, EGizmoAxis InAxis)
    {
        return GizmoPickMask | (static_cast<uint32>(InMode) << GizmoModeShift) |
               static_cast<uint32>(InAxis);
    }

    bool IsGizmoPickId(uint32 InPickId) { return (InPickId & GizmoPickMask) != 0u; }

    EGizmoAxis DecodeGizmoAxis(uint32 InPickId)
    {
        return static_cast<EGizmoAxis>(InPickId & GizmoAxisMask);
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

    case EKey::SpaceBar:
        if (Event == EInputEvent::Pressed)
        {
            // Translate(1), Rotate(2), Scale(3) modular cycle
            const int32 Current = static_cast<int32>(GizmoState.Mode) - 1;
            const int32 Next = (Current + 1) % 3;
            GizmoState.Mode = static_cast<EGizmoMode>(Next + 1);

            EndGizmoDrag();
        }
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

            bPendingLeftPressPick = true;
            if (GRenderer != nullptr)
            {
                GRenderer->RequestPick(SceneView, LastMouseX, LastMouseY, GizmoState);
            }
        }
        else if (Event == EInputEvent::Released)
        {
            bLeftMouseDown = false;
            EndGizmoDrag();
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

    if (bLeftMouseDown && bIsDraggingGizmo)
    {
        UpdateGizmoDrag(X, Y);
        return true;
    }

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
        GRenderer->RequestPick(SceneView, X, Y, GizmoState);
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
            if (IsGizmoPickId(PickId))
            {
                GizmoState.ActiveAxis = DecodeGizmoAxis(PickId);
                UE_LOG(LogEditor, Log, "Gizmo picked!!!");

                if (bLeftMouseDown)
                {
                    bIsDraggingGizmo = true;
                    DragStartMouseX = LastMouseX;
                    DragStartMouseY = LastMouseY;
                    DragStartActorLocation = (SelectedActor != nullptr)
                                                 ? SelectedActor->GetActorLocation()
                                                 : GizmoState.Origin;
                    DragStartActorRotation = (SelectedActor != nullptr)
                                                 ? SelectedActor->GetActorRotation()
                                                 : GizmoState.Rotation;
                }
            }
            else
            {
                if (!bLeftMouseDown)
                {
                    GizmoState.ActiveAxis = EGizmoAxis::None;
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
                                UE_LOG(LogEditor, Log,
                                       "Successfully Picked Actor! [UUID: %u] [Address: %p]",
                                       SelectedActor->GetRootComponent()->UUID, SelectedActor);
                            }
                        }
                        else
                        {
                            UE_LOG(LogEditor, Warning,
                                   "PickId %u received, but component not found in World map",
                                   PickId);
                        }
                    }
                    else
                    {
                        UE_LOG(LogEditor, Log, "No object picked (Background/Sky)");
                    }
                }
            }

            bPendingLeftPressPick = false;
        }
    }

    UpdateGizmoFromSelection();

    const FVector &L = CameraTransform.GetLocation();
    Input.ResetFrameInput();
}

void FEditorViewportClient::UpdateGizmoDrag(int32 InMouseX, int32 InMouseY)
{
    const float Pi = 3.14159265358979323846f;
    if (!bIsDraggingGizmo || SelectedActor == nullptr || SceneView == nullptr)
    {
        return;
    }

    if (GizmoState.Mode == EGizmoMode::Rotate)
    {
        float OriginScreenX = 0.0f;
        float OriginScreenY = 0.0f;
        if (!ProjectToScreen(*SceneView, DragStartActorLocation, OriginScreenX, OriginScreenY))
        {
            return;
        }

        const float DXStart = static_cast<float>(DragStartMouseX) - OriginScreenX;
        const float DYStart = static_cast<float>(DragStartMouseY) - OriginScreenY;
        const float DXCurrent = static_cast<float>(InMouseX) - OriginScreenX;
        const float DYCurrent = static_cast<float>(InMouseY) - OriginScreenY;

        const float StartAngle = std::atan2(DYStart, DXStart);
        const float CurrentAngle = std::atan2(DYCurrent, DXCurrent);
        float       DeltaAngle = CurrentAngle - StartAngle;

        // Wrap angle
        while (DeltaAngle > Math::Pi)
            DeltaAngle -= 2.0f * Math::Pi;
        while (DeltaAngle < -Math::Pi)
            DeltaAngle += 2.0f * Math::Pi;

        float RotationDeltaDegrees = DeltaAngle * (180.0f / Math::Pi);

        // Determine rotation sign based on axis orientation relative to camera
        FVector Normal(0.0f, 0.0f, 0.0f);
        switch (GizmoState.ActiveAxis)
        {
        case EGizmoAxis::X:
            Normal = FVector(1.0f, 0.0f, 0.0f);
            break;
        case EGizmoAxis::Y:
            Normal = FVector(0.0f, 1.0f, 0.0f);
            break;
        case EGizmoAxis::Z:
            Normal = FVector(0.0f, 0.0f, 1.0f);
            break;
        default:
            break;
        }

        const FVector ViewDir = GetForwardVector(CameraTransform);
        const float   Dot = Normal.Dot(ViewDir);
        if (Dot > 0.0f)
        {
            RotationDeltaDegrees *= -1.0f;
        }

        FRotator NewRotation = DragStartActorRotation;
        switch (GizmoState.ActiveAxis)
        {
        case EGizmoAxis::X:
            NewRotation.Roll = DragStartActorRotation.Roll + RotationDeltaDegrees;
            break;
        case EGizmoAxis::Y:
            NewRotation.Pitch = DragStartActorRotation.Pitch + RotationDeltaDegrees;
            break;
        case EGizmoAxis::Z:
            NewRotation.Yaw = DragStartActorRotation.Yaw + RotationDeltaDegrees;
            break;
        default:
            break;
        }

        SelectedActor->SetActorRotation(NewRotation);
        GizmoState.Rotation = SelectedActor->GetActorRotation();
        return;
    }

    const FVector AxisDir = GetAxisDirection(GizmoState.ActiveAxis);
    if (AxisDir.LengthSquare() <= 0.0f)
    {
        return;
    }

    float OriginScreenX = 0.0f;
    float OriginScreenY = 0.0f;
    float AxisEndScreenX = 0.0f;
    float AxisEndScreenY = 0.0f;

    if (!ProjectToScreen(*SceneView, DragStartActorLocation, OriginScreenX, OriginScreenY) ||
        !ProjectToScreen(*SceneView, DragStartActorLocation + AxisDir, AxisEndScreenX,
                         AxisEndScreenY))
    {
        return;
    }

    const float ScreenAxisX = AxisEndScreenX - OriginScreenX;
    const float ScreenAxisY = AxisEndScreenY - OriginScreenY;
    const float ScreenAxisLenSq = ScreenAxisX * ScreenAxisX + ScreenAxisY * ScreenAxisY;
    if (ScreenAxisLenSq <= 0.0001f)
    {
        return;
    }

    const float InvScreenAxisLen = 1.0f / std::sqrt(ScreenAxisLenSq);
    const float ScreenAxisNX = ScreenAxisX * InvScreenAxisLen;
    const float ScreenAxisNY = ScreenAxisY * InvScreenAxisLen;

    const float MouseDeltaX = static_cast<float>(InMouseX - DragStartMouseX);
    const float MouseDeltaY = static_cast<float>(InMouseY - DragStartMouseY);
    const float PixelAlongAxis = MouseDeltaX * ScreenAxisNX + MouseDeltaY * ScreenAxisNY;

    const float WorldUnitsPerPixel =
        ComputeStableWorldUnitsPerPixel(*SceneView, DragStartActorLocation, AxisDir);
    const float WorldDistance = PixelAlongAxis * WorldUnitsPerPixel;

    SelectedActor->SetActorLocation(DragStartActorLocation + AxisDir * WorldDistance);
    GizmoState.Origin = SelectedActor->GetActorLocation();
}

void FEditorViewportClient::EndGizmoDrag()
{
    bIsDraggingGizmo = false;
    bPendingLeftPressPick = false;
    GizmoState.ActiveAxis = EGizmoAxis::None;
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

    GRenderer->RenderFrame(SceneView, GizmoState);
}

void FEditorViewportClient::ResetInputState()
{
    Input = FEditorCameraInput();
    ResetVelocity();

    bLeftMouseDown = false;
    bRightMouseDown = false;
    bMiddleMouseDown = false;
    EndGizmoDrag();
}