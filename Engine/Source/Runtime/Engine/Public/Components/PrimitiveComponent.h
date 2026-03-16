#pragma once
#include "SceneComponent.h"

class UPrimitiveComponent : public USceneComponent
{
  public:
    static UClass *StaticClass();
    void           OnRegister() override;

    uint32 PickId = 0;
};