#pragma once
#include "PrimitiveComponent.h"

class UStaticMesh;

class USphereComp : public UPrimitiveComponent
{
  public:
    static UClass *StaticClass();

  public:
    UStaticMesh *StaticMesh = nullptr;
    // todo: 기본값 설정
    float Radius = 10.0f;
};