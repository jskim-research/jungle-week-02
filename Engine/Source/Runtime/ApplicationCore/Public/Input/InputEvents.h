#pragma once

#include "HAL/Platform.h"
#include "InputCoreTypes.h"
#include <cstdint>


struct FPointerEvent
{
    int32 X = 0;
    int32 Y = 0;
    int32 DeltaX = 0;
    int32 DeltaY = 0;
    EKey  MouseButton = EKey::Invalid;
};

struct FMouseWheelEvent
{
    float WheelDelta = 0.0f;
    int32 X = 0;
    int32 Y = 0;
};

struct FKeyEvent
{
    EKey Key = EKey::Invalid;
    bool bIsRepeat = false;
};