#pragma once

#include "Class.h"
#include "HAL/Platform.h"

class UObject
{
  public:
    UObject();
    virtual ~UObject();

    virtual int Test() { return 1; }

    static UClass *StaticClass();

    UClass *GetClass() const { return ClassPrivate; }
    void    SetClass(UClass *InClass) { ClassPrivate = InClass; }

  public:
    uint32 UUID = 0;
    uint32 InternalIndex = 0;

  private:
    UClass *ClassPrivate = nullptr;
};