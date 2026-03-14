#pragma once

#include "InputCoreTypes.h"
#include <cstdint>

struct FPointerEvent
{
    int32_t X = 0;
    int32_t Y = 0;
    int32_t DeltaX = 0;
    int32_t DeltaY = 0;
    EKey    MouseButton = EKey::Invalid;
};

struct FMouseWheelEvent
{
    float   WheelDelta = 0.0f;
    int32_t X = 0;
    int32_t Y = 0;
};

struct FKeyEvent
{
    EKey Key = EKey::Invalid;
    bool bIsRepeat = false;
};