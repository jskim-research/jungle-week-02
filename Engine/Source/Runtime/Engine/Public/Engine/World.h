#pragma once

#include "Containers/Array.h"

class AActor;

class UWorld
{
  public:
    UWorld();
    ~UWorld();

    void AddActor(AActor *InActor);
    void AddActors(const TArray<AActor *> &InActors);
    void RemoveActor(AActor *InActor);
    void Clear();

    TArray<AActor *>       &GetActors();
    const TArray<AActor *> &GetActors() const;

  private:
    TArray<AActor *> Actors;
};