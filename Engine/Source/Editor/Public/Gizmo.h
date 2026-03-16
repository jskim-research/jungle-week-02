#pragma once
#include "HAL/Platform.h"

enum class EGizmoMode : uint8
{
    None,
    Translate,
    Rotate,
    Scale
};

enum class EGizmoSpace : uint8
{
    World,
    Local
};

enum class EGizmoAxis : uint8
{
    None,
    X,
    Y,
    Z
};