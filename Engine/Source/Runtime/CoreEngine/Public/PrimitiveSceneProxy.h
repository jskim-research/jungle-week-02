#pragma once

#include "Math/Matrix.h"

class UPrimitiveComponent;

class FPrimitiveSceneProxy
{
  public:
    FPrimitiveSceneProxy(UPrimitiveComponent *InComponent);
    virtual ~FPrimitiveSceneProxy() = default;

    const FMatrix &GetModelMatrix() const { return ModelMatrix; }

  protected:
    FMatrix ModelMatrix = FMatrix::Identity;
};