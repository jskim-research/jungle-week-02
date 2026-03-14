#pragma once
#include "PrimitiveComponent.h"

class UStaticMesh;

class UCubeComp : public UPrimitiveComponent
{
    UStaticMesh *StaticMesh = nullptr;
    FVector      BoxExtent;
};