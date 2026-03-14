#pragma once

#include "Editor/public/Camera/EditorCameraInput.h"
#include "GenericApplicationMessageHandler.h"
#include "Runtime/Core/Public/HAL/Platform.h"

class FEditorViewportClient;
struct FKeyEvent;
struct FPointerEvent;
struct FMouseWheelEvent;

class FEditorViewport : public FGenericApplicationMessageHandler
{
  public:
    explicit FEditorViewport(FEditorViewportClient *InViewportClient);

    virtual bool OnKeyDown(const FKeyEvent &InKeyEvent) override;
    virtual bool OnKeyUp(const FKeyEvent &InKeyEvent) override;

    virtual bool OnMouseButtonDown(const FPointerEvent &InMouseEvent) override;
    virtual bool OnMouseButtonUp(const FPointerEvent &InMouseEvent) override;
    virtual bool OnMouseMove(const FPointerEvent &InMouseEvent) override;
    virtual bool OnMouseWheel(const FMouseWheelEvent &InWheelEvent) override;

    void Tick(float InDeltaTime);
    void Draw(int32 InWindowWidth, int32 InWindowHeight);

    FEditorViewportClient *GetViewportClient() const { return ViewportClient; }

  private:
    void SubmitCameraInput(float InDeltaTime);
    void ResetTransientInput();

    bool HandleImGuiKeyDown(const FKeyEvent &InKeyEvent);
    bool HandleImGuiMouseButtonDown(const FPointerEvent &InMouseEvent);

  private:
    FEditorViewportClient *ViewportClient = nullptr;
    FEditorCameraInput     CameraInput;
};