#pragma once
#include "Math/Vector.h"
#include "Object.h"

class AActor;

class UActorComponent : public UObject
{
  public:
    void SetOwner(AActor *InOwner) { Owner = InOwner; }
    AActor *GetOwner() const { return Owner; }
    void RegisterComponent();
    virtual void    OnRegister();

    bool IsRegistered() const;

  public:
    AActor *Owner;
    bool    bRegistered = false;
};