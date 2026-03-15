#pragma once
#include "Math/Vector.h"
#include "Object.h"

class USceneComponent : public UObject
{
  public:
    static UClass *StaticClass();

  public:
    FVector RelativeLocation;
    FVector RelativeRotation;
    FVector RelativeScale3D;
};