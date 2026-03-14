#include "Object.h"
#include "Class.h"

UClass::UClass(const char *InName, const UClass *InSuperClass)
    : Name(InName), SuperClass(InSuperClass)
{
}

const char *UClass::GetName() const { return Name; }

const UClass *UClass::GetSuperClass() const { return SuperClass; }

bool UClass::IsChildOf(const UClass *Other) const
{
    for (const UClass *Current = this; Current != nullptr; Current = Current->GetSuperClass())
    {
        if (Current == Other)
        {
            return true;
        }
    }

    return false;
}