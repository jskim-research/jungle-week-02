#include "Class.h"
#include "Components/SphereComp.h"

UClass *USphereComp::StaticClass()
{
    static UClass StaticCls("USphereComp", UPrimitiveComponent::StaticClass(), sizeof(USphereComp));
    return &StaticCls;
}