#pragma once
#include "Engine/Source/Runtime/Core/Public/HAL/Platform.h"
class UPrimitiveComponent;

class FPrimitiveSceneProxy
{
  public:
    FPrimitiveSceneProxy(UPrimitiveComponent *InComponent);

    uint32 PickId = 0;

  private:
};
