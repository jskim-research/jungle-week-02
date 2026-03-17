#pragma once

#include "Containers/Array.h"
#include "Math/Vector.h"
#include "PrimitiveSceneProxy.h"
#include "Runtime/Renderer/Public/Scene.h"
#include <map>

class AActor;
class UClass;
class UPrimitiveComponent;

class UWorld
{
  public:
    UWorld();
    ~UWorld();

    void AddActor(AActor *InActor);
    void AddActors(const TArray<AActor *> &InActors);
    void RemoveActor(AActor *InActor);
    void ClearActors();
    void ClearPrimitives();
    void ClearAll();

    void AddPrimitive(FPrimitiveSceneProxy *InPrimitive);

    TArray<AActor *>       &GetActors();
    const TArray<AActor *> &GetActors() const;

    /** Rotation 등 Transform 은 향후 수정 */
    AActor *SpawnActor(UClass *Class, const FVector *Location);

    FScene *GetScene() const;
    void    SetScene(FScene *InScene) { Scene = InScene; }

    uint32 RegisterComponent(UPrimitiveComponent* Component);
    UPrimitiveComponent* FindComponentByPickId(uint32 PickId);

  private:
    TArray<AActor *> Actors;
    FScene                        *Scene;

    uint32 NextPickId = 1;
    std::map<uint32, UPrimitiveComponent*> PickIdToComponentMap;
};