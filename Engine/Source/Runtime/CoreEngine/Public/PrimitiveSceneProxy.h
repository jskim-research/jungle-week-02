#pragma once

#include "Math/Matrix.h"

class UPrimitiveComponent;

class FPrimitiveSceneProxy
{
  public:
    FPrimitiveSceneProxy(UPrimitiveComponent *InComponent);

    const FMatrix &GetModelMatrix() const { return ModelMatrix; }

  protected:
    FMatrix ModelMatrix = FMatrix::Identity;
};