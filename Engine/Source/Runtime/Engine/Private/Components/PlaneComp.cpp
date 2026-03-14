#include "Components/PlaneComp.h"
#include "Class.h"

UClass *UPlaneComp::StaticClass()
{
    static UClass StaticCls("UPlaneComp", UPrimitiveComponent::StaticClass());
    return &StaticCls;
}