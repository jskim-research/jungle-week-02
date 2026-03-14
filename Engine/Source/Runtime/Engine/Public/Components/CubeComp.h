#pragma once
#include "PrimitiveComponent.h"

class UStaticMesh;

class UCubeComp : public UPrimitiveComponent
{
  public:
    static UClass *StaticClass();

  public:
    UStaticMesh *StaticMesh = nullptr;
    // todo: 기본값 설정
    FVector BoxExtent;
};