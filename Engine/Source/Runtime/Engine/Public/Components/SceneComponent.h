#pragma once
#include "Math/FVector.h"
#include "Engine/Source/Runtime/CoreUObject/Public/UObject.h"

class USceneComponent : public UObject
{
  public:
    FVector RelativeLocation;
    FVector RelativeRotation;
    FVector RelativeScale3D;
};
