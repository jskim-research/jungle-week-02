#pragma once

#include "Containers/Array.h"
#include "HAL/Platform.h"
#include "UClass.h"

class UObject
{
  public:
    uint32  UUID;
    uint32  InternalIndex; // Index of GUObjectArray
    UClass *ClassPrivate;
};

extern TArray<UObject *> GUObjectArray;
