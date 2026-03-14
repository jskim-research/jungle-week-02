#pragma once
#include "Components/PrimitiveComponent.h"
#include "Containers/Array.h"
#include "Engine/Source/Runtime/Engine/Public/PrimitiveSceneProxy.h"

class FScene
{
  public:
    TArray<FPrimitiveSceneProxy *> Primitives;

    void AddPrimitive(FPrimitiveSceneProxy *InPrimitiveSceneProxy)
    {
        Primitives.push_back(InPrimitiveSceneProxy);
    }
};