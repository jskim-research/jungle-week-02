#pragma once

#include "Runtime/Core/Public/Math/Vector.h"
#include "Runtime/Core/Public/Math/Rotator.h"

struct FViewportCameraTransform
{
  public:
    const FVector  &GetLocation() const { return ViewLocation; }
    const FRotator &GetRotation() const { return ViewRotation; }

    void SetLocation(const FVector &InLocation) { ViewLocation = InLocation; }
    void SetRotation(const FRotator &InRotation) { ViewRotation = InRotation; }

  private:
    FVector  ViewLocation;
    FRotator ViewRotation;
};