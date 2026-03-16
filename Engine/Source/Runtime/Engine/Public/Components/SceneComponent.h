#pragma once
#include "Math/Vector.h"
#include "Object.h"
#include "ActorComponent.h"

class USceneComponent : public UActorComponent
{
  public:
    static UClass *StaticClass();

  public:
    FVector RelativeLocation;
    FVector RelativeRotation;
    FVector RelativeScale3D;
};