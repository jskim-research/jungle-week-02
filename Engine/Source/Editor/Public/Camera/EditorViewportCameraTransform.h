#pragma once

#include "Runtime/Core/Public/Math/Rotator.h"
#include "Runtime/Core/Public/Math/Vector.h"


struct FViewportCameraTransform
{
  public:
    const FVector  &GetLocation() const { return CaemeraLocation; }
    const FRotator &GetRotation() const { return ViewRotation; }

    void SetLocation(const FVector &InLocation) { CaemeraLocation = InLocation; }
    void SetRotation(const FRotator &InRotation) { ViewRotation = InRotation; }

  private:
    FVector  CaemeraLocation;
    FRotator ViewRotation;
};