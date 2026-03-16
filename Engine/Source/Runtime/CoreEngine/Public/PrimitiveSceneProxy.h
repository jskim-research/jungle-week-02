#pragma once

#include "Math/Matrix.h"

class FPrimitiveSceneProxy
{
  public:
    virtual ~FPrimitiveSceneProxy() = default;

  public:
    FMatrix ModelMatrix = FMatrix::Identity;
};