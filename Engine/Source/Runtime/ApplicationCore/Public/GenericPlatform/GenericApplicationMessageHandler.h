#pragma once

#include "HAL/Platform.h"
#include "Input/InputEvents.h"
#include <cstdint>


class FGenericApplicationMessageHandler
{
  public:
    virtual ~FGenericApplicationMessageHandler() = default;

    virtual bool OnKeyDown(const FKeyEvent &InKeyEvent) { return false; }
    virtual bool OnKeyUp(const FKeyEvent &InKeyEvent) { return false; }

    virtual bool OnMouseDown(const FPointerEvent &InMouseEvent) { return false; }
    virtual bool OnMouseUp(const FPointerEvent &InMouseEvent) { return false; }
    virtual bool OnMouseDoubleClick(const FPointerEvent &InMouseEvent) { return false; }
    virtual bool OnMouseMove(const FPointerEvent &InMouseEvent) { return false; }
    virtual bool OnMouseWheel(const FMouseWheelEvent &InWheelEvent) { return false; }

    virtual bool OnWindowResized(int32 InWidth, int32 InHeight) { return false; }
    virtual bool OnWindowClose() { return false; }
    virtual bool OnWindowActivated() { return false; }
    virtual bool OnWindowDeactivated() { return false; }
};