#pragma once
#include "UPrimitiveComponent.h"

class UStaticMesh;

class USphereComp : public UPrimitiveComponent
{
  public:
    UStaticMesh *StaticMesh = nullptr;
    float        Radius;
};