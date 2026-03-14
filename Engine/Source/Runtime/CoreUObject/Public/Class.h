#pragma once

class UClass
{
  public:
    UClass *SuperClass;

public:
    UClass* GetSuperClass() const;
};