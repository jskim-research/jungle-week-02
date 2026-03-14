#pragma once

struct FKeyEvent;
struct FPointerEvent;
struct FMouseWheelEvent;

class FGenericApplicationMessageHandler
{
  public:
    virtual ~FGenericApplicationMessageHandler() = default;

    virtual bool OnKeyDown(const FKeyEvent &InKeyEvent) = 0;
    virtual bool OnKeyUp(const FKeyEvent &InKeyEvent) = 0;

    virtual bool OnMouseButtonDown(const FPointerEvent &InMouseEvent) = 0;
    virtual bool OnMouseButtonUp(const FPointerEvent &InMouseEvent) = 0;
    virtual bool OnMouseMove(const FPointerEvent &InMouseEvent) = 0;
    virtual bool OnMouseWheel(const FMouseWheelEvent &InWheelEvent) = 0;
};