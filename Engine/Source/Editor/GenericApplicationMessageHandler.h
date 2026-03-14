#pragma once
class FGenericApplicationMessageHandler
{
  public:
    virtual bool OnKeyDown(const FKeyEvent &InKeyEvent) = 0;
    virtual bool OnKeyUp(const FKeyEvent &InKeyEvent) = 0;
    virtual bool OnMouseDown(const FPointerEvent &InMouseEvent) = 0;
    virtual bool OnMouseUp(const FPointerEvent &InMouseEvent) = 0;
    virtual bool OnMouseMove(const FPointerEvent &InMouseEvent) = 0;
    virtual bool OnMouseWheel(const FMouseWheelEvent &InWheelEvent) = 0;

  private:
    bool HandleImGuiKeyDown(const FKeyEvent &InKeyEvent);
    bool HandleImGuiMouseDown(const FPointerEvent &InMouseEvent);
    bool HandleViewportCameraInput(const FPointerEvent &InMouseEvent);
};