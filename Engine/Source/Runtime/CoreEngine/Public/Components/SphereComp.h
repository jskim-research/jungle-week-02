#pragma once
#include "PrimitiveComponent.h"

class UStaticMesh;

class USphereComp : public UPrimitiveComponent
{
  public:
    USphereComp();
    static UClass *StaticClass();

  public:
    void OnRegister() override;
    // todo: 기본값 설정
    float Radius = 10.0f;
};