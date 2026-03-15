#include "Components/CubeComp.h"
#include "Class.h"

UClass *UCubeComp::StaticClass()
{
    static UClass StaticCls("UCubeComp", UPrimitiveComponent::StaticClass(), sizeof(UCubeComp));
    return &StaticCls;
}