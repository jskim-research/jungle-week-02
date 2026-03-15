#pragma once

#include "GenericPlatform/GenericApplicationMessageHandler.h"

class FEditorViewport : public FGenericApplicationMessageHandler
{
  public:
    virtual bool OnKeyDown(const FKeyEvent &InKeyEvent) override;
    virtual bool OnKeyUp(const FKeyEvent &InKeyEvent) override;
    virtual bool OnMouseDown(const FPointerEvent &InMouseEvent) override;
    virtual bool OnMouseUp(const FPointerEvent &InMouseEvent) override;
    virtual bool OnMouseMove(const FPointerEvent &InMouseEvent) override;
    virtual bool OnMouseWheel(const FMouseWheelEvent &InWheelEvent) override;

  private:
    bool HandleImGuiKeyDown(const FKeyEvent &InKeyEvent);
    bool HandleImGuiMouseDown(const FPointerEvent &InMouseEvent);
    bool HandleViewportCameraInput(const FPointerEvent &InMouseEvent);
};