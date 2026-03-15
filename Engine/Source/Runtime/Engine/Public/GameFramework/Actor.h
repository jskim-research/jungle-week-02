#pragma once

#include "Containers/Array.h"
#include "Object.h"

class USceneComponent;

class AActor : public UObject
{
  public:
    static UClass *StaticClass();

    int Test() override { return 2; }

  public:
    USceneComponent *RootComponent = nullptr;
};