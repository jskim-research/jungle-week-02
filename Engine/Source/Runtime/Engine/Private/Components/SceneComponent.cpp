#include "Components/SceneComponent.h"
#include "Class.h"

UClass *USceneComponent::StaticClass()
{
    static UClass StaticCls("USceneComponent", nullptr, sizeof(USceneComponent));
    return &StaticCls;
}
