#pragma once

#include "UClass.h"
#include "UObject.h"

class FObjectFactory
{
  public:
    static UObject *ConstructObject(UClass *Class);
};
