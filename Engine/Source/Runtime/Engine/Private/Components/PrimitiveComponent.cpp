#include "Components/PrimitiveComponent.h"
#include "Class.h"

UClass *UPrimitiveComponent::StaticClass()
{
    static UClass StaticCls("UPrimitiveComponent", USceneComponent::StaticClass(), sizeof(UPrimitiveComponent));
    return &StaticCls;
}