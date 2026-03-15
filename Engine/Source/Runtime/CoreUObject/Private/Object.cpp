#include "Object.h"

UObject::UObject() : ClassPrivate(UObject::StaticClass()) {}

UClass *UObject::StaticClass()
{
    static UClass ObjectClass("UObject", nullptr);
    return &ObjectClass;
}