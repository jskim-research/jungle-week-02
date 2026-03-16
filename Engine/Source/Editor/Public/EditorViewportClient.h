#pragma once

#include "ComputedView.h"
#include "EditorViewportTypes.h"
#include "HAL/Platform.h"
#include "Input/InputEvent.h"

class UWorld;
class AActor;
class FSceneView;
class FRendererModule;

class FEditorViewportClient
{
  public:
    FEditorViewportClient() = default;

    explicit FEditorViewportClient(const FEditorCameraControllerConfig &InConfig) : Config(InConfig)
    {
    }

    void    SetWorld(UWorld *InWorld) { World = InWorld; }
    UWorld *GetWorld() const { return World; }

    void SetViewLocation(const FVector &InLocation);
    void SetViewRotation(const FRotator &InRotation);

    const FVector  &GetViewLocation() const { return CameraTransform.GetLocation(); }
    const FRotator &GetViewRotation() const { return CameraTransform.GetRotation(); }

    void SetCameraLocation(const FVector &InLocation);
    void SetCameraRotation(float InYawDegrees, float InPitchDegrees, float InRollDegrees = 0.0f);
    void SetCameraFov(float InVerticalFovDegrees);
    void SetProjectionMode(EEditorProjectionMode InProjectionMode);

    FVector GetCameraLocation() const;
    void    GetCameraRotation(float &OutYawDegrees, float &OutPitchDegrees,
                              float &OutRollDegrees) const;
    float   GetCameraFov() const;

    void SetCameraLocation(const FVector &InLocation);
    void SetCameraRotation(float InYawDegrees, float InPitchDegrees, float InRollDegrees = 0.0f);
    void SetCameraFov(float InVerticalFovDegrees);
    void SetProjectionMode(EEditorProjectionMode InProjectionMode);
    
    FVector GetCameraLocation() const;
    void GetCameraRotation(float &OutYawDegrees, float &OutPitchDegrees, float &OutRollDegrees) const;
    float GetCameraFov() const;

    FViewportCameraTransform       &GetCameraTransform() { return CameraTransform; }
    const FViewportCameraTransform &GetCameraTransform() const { return CameraTransform; }

    const FEditorViewportViewState &GetViewState() const { return ViewState; }

    void    SetSelectedActor(AActor *InActor);
    AActor *GetSelectedActor() const { return SelectedActor; }

    FGizmoState       &GetGizmoState() { return GizmoState; }
    const FGizmoState &GetGizmoState() const { return GizmoState; }

    bool                InputKey(EKey Key, EInputEvent Event);
    bool                InputAxis(EKey Key, float Delta);
    bool                MouseMove(int32 X, int32 Y);
    bool                CapturedMouseMove(int32 DeltaX, int32 DeltaY);
    void                ProcessClick(int32 X, int32 Y);
    EPointerReleaseType GetReleaseType(int32 X, int32 Y) const;

    void Tick(float DeltaTime);
    void Draw(FRendererModule &Renderer, const FSceneView &View);

    void SetShowGrid(bool bInShowGrid) { bShowGrid = bInShowGrid; }
    void SetShowAxes(bool bInShowAxes) { bShowAxes = bInShowAxes; }
    void SetShowGizmo(bool bInShowGizmo)
    {
        bShowGizmo = bInShowGizmo;
        UpdateGizmoFromSelection();
    }

    bool IsGridVisible() const { return bShowGrid; }
    bool IsAxesVisible() const { return bShowAxes; }
    bool IsGizmoVisible() const { return bShowGizmo; }

    static FEditorComputedView BuildComputedView(const FViewportCameraTransform &InCameraTransform,
                                                 const FEditorViewportViewState &InViewState,
                                                 float InViewportWidth, float InViewportHeight);

  private:
    void ResetVelocity();
    void UpdateCamera(float InDeltaTime);
    void UpdateRotation(float InDeltaTime);
    void UpdateFreeMove(float InDeltaTime);
    void UpdatePan(float InDeltaTime);
    void UpdateZoom(float InDeltaTime);
    void UpdateGizmoFromSelection();

    static float Clamp(float InValue, float InMinValue, float InMaxValue);

  private:
    void ResetVelocity();

    FEditorCameraControllerConfig Config;
    FEditorCameraInput            Input;
    FViewportCameraTransform      CameraTransform;
    FEditorViewportViewState      ViewState;

    AActor     *SelectedActor = nullptr;
    FGizmoState GizmoState;

    FVector LinearVelocity = FVector(0.0f, 0.0f, 0.0f);
    float   FovVelocity = 0.0f;

    bool bLeftMouseDown = false;
    bool bRightMouseDown = false;
    bool bMiddleMouseDown = false;

    int32 MouseDownX = 0;
    int32 MouseDownY = 0;
    int32 LastMouseX = 0;
    int32 LastMouseY = 0;

    bool bShowGrid = true;
    bool bShowAxes = true;
    bool bShowGizmo = true;
    bool bRealtime = true;
};
