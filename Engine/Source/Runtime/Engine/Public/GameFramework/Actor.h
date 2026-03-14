#pragma once

#include "Containers/Array.h"
#include "Object.h"

class USceneComponent;

class AActor : public UObject
{
  public:
    static UClass *StaticClass();

  public:
    USceneComponent *RootComponent = nullptr;
};