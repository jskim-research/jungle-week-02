#pragma once

#include "Class.h"
#include "Containers/Array.h"
#include "HAL/Platform.h"

class UObject
{
  public:
    uint32  UUID;
    uint32  InternalIndex; // Index of GUObjectArray
    UClass *ClassPrivate;
};