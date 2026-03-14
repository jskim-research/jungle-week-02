#pragma once

#include "Containers/Array.h"
#include "Math/FVector.h"
#include "UObject.h"

struct FVertex
{
    FVector   Position;
    FVector   Normal;
};

class UStaticMesh : public UObject
{
  public:
    TArray<FVertex> Vertices;
    TArray<uint32>  Indices;

  public:
    bool IsValid() const { return Vertices.size() > 0 && Indices.size() > 0; }
};