#pragma once
#include "Editor/public/Camera/ComputedView.h"
#include "Editor/public/Camera/EditorCameraConfig.h"
#include "Editor/public/Camera/EditorCameraController.h"
#include "Editor/public/Camera/EditorCameraInput.h"
#include "Editor/public/Camera/EditorViewportCameraState.h"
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

struct FViewportCameraTransform
{
public:
    const FVector& GetLocation() const { return ViewLocation; }
    const FRotator& GetRotation() const { return ViewRotation; }

    void SetLocation(const FVector& InLocation) { ViewLocation = InLocation; }
    void SetRotation(const FRotator& InRotation) { ViewRotation = InRotation; }

private:
    FVector  ViewLocation;
    FRotator ViewRotation;
};

class FEditorViewportClient
{
  public:
    void    SetWorld(UWorld *InWorld) { World = InWorld; }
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

    FViewportCameraTransform       &GetCameraTransform() { return CameraTransform; }
    const FViewportCameraTransform &GetCameraTransform() const { return CameraTransform; }

  private:
    UWorld *World = nullptr;

    FViewportCameraTransform CameraTransform;

    float MoveSpeed = 300.0f;
    float TurnSpeed = 0.1f;
    float ZoomSpeed = 50.0f;

    bool bLeftMouseDown = false;
    bool bRightMouseDown = false;
    bool bMiddleMouseDown = false;

    int32 LastMouseX = 0;
    int32 LastMouseY = 0;

    AActor *SelectedActor = nullptr;

    bool bShowGrid = true;
    bool bRealtime = true;
};