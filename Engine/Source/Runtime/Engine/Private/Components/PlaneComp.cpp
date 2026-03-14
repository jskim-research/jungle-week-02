#include "Class.h"
#include "Components/PlaneComp.h"

UClass *UPlaneComp::StaticClass()
{
    static UClass StaticCls("UPlaneComp", UPrimitiveComponent::StaticClass());
    return &StaticCls;
}