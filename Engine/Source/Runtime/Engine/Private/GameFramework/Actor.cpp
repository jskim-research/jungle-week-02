#include "GameFramework/Actor.h"
#include "Class.h"
#include "Object.h"

UClass *AActor::StaticClass()
{
    static UClass ActorClass("AActor", UObject::StaticClass(), sizeof(AActor));
    return &ActorClass;
}