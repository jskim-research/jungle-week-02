#pragma once
#include "UMeshComponent.h"

class UStaticMesh;

class UStaticMeshComponent : public UMeshComponent
{
  public:
    UStaticMesh *StaticMesh = nullptr;

  public:
    void SetStaticMesh(UStaticMesh *InMesh) { StaticMesh = InMesh; }

    UStaticMesh *GetStaticMesh() const { return StaticMesh; }
};