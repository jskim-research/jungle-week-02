#pragma once
#include "Editor/public/Camera/ComputedView.h"
#include "Editor/public/Camera/EditorCameraConfig.h"
#include "Editor/public/Camera/EditorCameraInput.h"
#include "Editor/public/Camera/EditorViewportCameraTransform.h"
#include "Editor/public/Camera/EditorViewportViewState.h"
#include "Editor/public/Camera/ViewportViewBuilder.h"
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"
#include "Engine/Source/Runtime/Renderer/public/SceneView.h"
#include "Math/Rotator.h"
#include "Runtime/Core/Public/Math/Vector.h"
#include "GameFramework/Actor.h"
#include "Input/InputEvent.h"

class FSceneView;
class UWorld;

class FEditorViewportClient
{
  public:
    FEditorViewportClient();
    FEditorViewportClient(const FEditorCameraControllerConfig &InConfig);

    /**
     * Write the current FSceneView used for rendering.
     *
     * The FSceneView contains camera-related data such as the View and Projection
     * matrices as well as screen-space information
     *
     * \param InScreenView Pointer to the scene view containing the current camera
     *                     and screen-space information.
     */
    void Draw(float InViewportWidth, float InViewportHeight);

    /**
     * this function is called every frame by the editor to update the camera transform based on the
     * current CameraTransformState.
     * 
     * UpdateRotation(InOutCameraTransform, InInput, InDeltaTime);
     * UpdateFreeMove(InOutCameraTransform, InInput, InDeltaTime);
     * UpdatePan(InOutCameraTransform, InOutViewState, InInput, InDeltaTime);
     * UpdateZoom(InOutCameraTransform, InOutViewState, InInput, InDeltaTime);
     * 
     * \param InDeltaTime
     */
    void    Update(float InDeltaTime);

    void SetScreenView(FSceneView *InScreenView);

    void    SetWorld(UWorld *InWorld);
    UWorld *GetWorld() const { return World; }

    bool InputKey(EKey Key, EInputEvent Event);
    bool InputAxis(EKey Key, float Delta);
    bool MouseMove(int32 X, int32 Y);
    bool CapturedMouseMove(int32 DeltaX, int32 DeltaY);
    void ProcessClick(int32 X, int32 Y);
    bool IsClickRelease(int32 X, int32 Y) const;

    const FVector  &GetViewLocation() const { return CameraTransform.GetLocation(); }
    const FRotator &GetViewRotation() const { return CameraTransform.GetRotation(); }

    void SetViewLocation(const FVector &InLocation) { CameraTransform.SetLocation(InLocation); }
    void SetViewRotation(const FRotator &InRotation) { CameraTransform.SetRotation(InRotation); }

    void SetCameraLocation(const FVector &InLocation);
    void SetCameraRotation(float InYawDegrees, float InPitchDegrees, float InRollDegrees = 0.0f);
    void SetCameraFov(float InVerticalFovDegrees);
    void SetProjectionMode(EEditorProjectionMode InProjectionMode);
    
    FVector GetCameraLocation() const;
    void GetCameraRotation(float &OutYawDegrees, float &OutPitchDegrees, float &OutRollDegrees) const;
    float GetCameraFov() const;

    FViewportCameraTransform       &GetCameraTransform() { return CameraTransform; }
    const FViewportCameraTransform &GetCameraTransform() const { return CameraTransform; }

  private:
    void ResetVelocity();

    void UpdateInternal(FViewportCameraTransform &InOutCameraTransform,
                        FEditorViewportViewState &InOutViewState, 
                        const FEditorCameraInput &InInput,
                        float InDeltaTime);

    void UpdateRotation(FViewportCameraTransform &InOutCameraTransform,
                        const FEditorCameraInput &InInput, float InDeltaTime);

    void UpdateFreeMove(FViewportCameraTransform &InOutCameraTransform,
                        const FEditorCameraInput &InInput, float InDeltaTime);

    void UpdatePan(FViewportCameraTransform       &InOutCameraTransform,
                   const FEditorViewportViewState &InViewState, 
                   const FEditorCameraInput &InInput,
                   float InDeltaTime);

    void UpdateZoom(FViewportCameraTransform &InOutCameraTransform,
                    FEditorViewportViewState &InOutViewState, 
                    const FEditorCameraInput &InInput,
                    float InDeltaTime);

    static float Clamp(float InValue, float InMinValue, float InMaxValue);

  private:
    UWorld *World = nullptr;
    FSceneView *ScreenView = nullptr;

    FEditorCameraControllerConfig Config;
    FEditorCameraInput Input;
    FViewportCameraTransform CameraTransform;
    FEditorViewportViewState ViewState;

    FVector LinearVelocity = FVector(0.0f, 0.0f, 0.0f);
    float   FovVelocity = 0.0f;

    float MoveSpeed = 300.0f;
    float TurnSpeed = 0.1f;
    float ZoomSpeed = 50.0f;

    bool bLeftMouseDown = false;
    bool bRightMouseDown = false;
    bool bMiddleMouseDown = false;

    int32 LastMouseX = 0;
    int32 LastMouseY = 0;

    // 클릭 판정을 위한 멤버 변수들
    int32 LeftPressX = 0;
    int32 LeftPressY = 0;
    bool  bLeftDragged = false;
    bool  bPendingLeftClickRelease = false;

    AActor *SelectedActor = nullptr;

    bool bShowGrid = true;
    bool bRealtime = true;
};
