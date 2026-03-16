#include "Runtime/Engine/Public/PrimitiveSceneProxy.h"
#include "Components/PrimitiveComponent.h"

FPrimitiveSceneProxy::FPrimitiveSceneProxy(UPrimitiveComponent *InComponent) 
{
    PickId = InComponent->PickId;
}
