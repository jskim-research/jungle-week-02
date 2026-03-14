#pragma once

#include <cstdint>

class UObject;

class UClass
{
  public:
    UClass(const char *InName, const UClass *InSuperClass);

    const char   *GetName() const;
    const UClass *GetSuperClass() const;

    bool     IsChildOf(const UClass *Other) const;

  private:
    const char   *Name;
    const UClass *SuperClass;
};