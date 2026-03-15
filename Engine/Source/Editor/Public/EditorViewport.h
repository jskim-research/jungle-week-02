#pragma once
#include "Editor/public/EditorViewportClient.h"
#include "Editor/public/Camera/EditorCameraInput.h"
#include "Runtime/ApplicationCore/Public/GenericPlatform/GenericApplicationMessageHandler.h"
#include "Runtime/Core/Public/HAL/Platform.h"

class FEditorViewportClient;
class UWorld;

class FEditorViewport : public FGenericApplicationMessageHandler
{
  public:
    FEditorViewport();
    virtual ~FEditorViewport();

    virtual bool OnKeyDown(const FKeyEvent &InKeyEvent) override;
    virtual bool OnKeyUp(const FKeyEvent &InKeyEvent) override;

    virtual bool OnMouseDown(const FPointerEvent &InMouseEvent) override;
    virtual bool OnMouseUp(const FPointerEvent &InMouseEvent) override;
    virtual bool OnMouseMove(const FPointerEvent &InMouseEvent) override;
    virtual bool OnMouseWheel(const FMouseWheelEvent &InWheelEvent) override;

    virtual bool OnWindowResized(int32 InWidth, int32 InHeight) override;

    void Tick(float InDeltaTime);
    void Draw(int32 InWindowWidth, int32 InWindowHeight);

    void SetWorld(UWorld *InWorld);

    FEditorViewportClient *GetViewportClient() const { return ViewportClient; }

  private:
    void SubmitCameraInput(float InDeltaTime);
    void ResetTransientInput();

    bool HandleImGuiKeyDown(const FKeyEvent &InKeyEvent);
    bool HandleImGuiMouseDown(const FPointerEvent &InMouseEvent);
    bool HandleViewportCameraInput(const FPointerEvent &InMouseEvent);
  
  private:
    FEditorViewportClient *ViewportClient = nullptr;
    FEditorCameraInput     CameraInput;

    // Track modifier state since teammate's events don't seem to have bitfields for them
    bool bIsAltDown = false;
    bool bIsShiftDown = false;
    bool bIsControlDown = false;
};