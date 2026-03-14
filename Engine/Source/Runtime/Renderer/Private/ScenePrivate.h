#pragma once
#include "Containers/Array.h"
#include "Components/UPrimitiveComponent.h"
#include "Engine/Source/Runtime/Engine/Public/PrimitiveSceneProxy.h"

class FScene
{
  public:
    TArray<FPrimitiveSceneProxy*> Primitives;

    void AddPrimitive(FPrimitiveSceneProxy *InPrimitiveSceneProxy) { Primitives.push_back(InPrimitiveSceneProxy); }
};
