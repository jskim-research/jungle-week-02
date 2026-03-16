#pragma once

#include "HAL/Platform.h"
#include "InputCoreTypes.h"
#include <cstdint>

//todo: 파일명 InputEvent로 변경하기
enum class EInputEvent
{
    Pressed,
    Released,
    Repeat,
    DoubleClick,
    Axis
};