#pragma once
#include "UPrimitiveComponent.h"

class UStaticMesh;

class UCubeComp : public UPrimitiveComponent
{
    UStaticMesh *StaticMesh = nullptr;
    FVector      BoxExtent;
};