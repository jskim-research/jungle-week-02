#pragma once

#include "Containers/Array.h"
#include "Math/Rotator.h"
#include "Math/Vector.h"
#include "Object.h"


class USceneComponent;

class AActor : public UObject
{
  public:
    static UClass *StaticClass();

    int Test() override { return 2; }

  public:
    FVector  GetActorLocation() const;
    FRotator GetActorRotation() const;
    FVector  GetActorScale3D() const;

    void SetActorLocation(const FVector &InLocation);
    void SetActorRotation(const FRotator &InRotation);
    void SetActorScale3D(const FVector &InScale);

  public:
    USceneComponent *RootComponent = nullptr;
};