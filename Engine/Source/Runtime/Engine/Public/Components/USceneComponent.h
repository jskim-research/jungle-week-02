#pragma once
#include "Math/FVector.h"
#include "UObject.h"

class USceneComponent : public UObject
{
  public:
    FVector RelativeLocation;
    FVector RelativeRotation;
    FVector RelativeScale3D;
};
