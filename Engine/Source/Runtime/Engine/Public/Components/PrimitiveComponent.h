#pragma once
#include "SceneComponent.h"

class UPrimitiveComponent : public USceneComponent
{
  public:
    static UClass *StaticClass();
    void           OnRegister() override;
};