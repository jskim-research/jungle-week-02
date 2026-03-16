#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Runtime/CoreUObject/Public/UObject/UObjectGlobals.h"
#include "Runtime/Engine/Public/Components/SceneComponent.h"

UWorld::UWorld() = default;

UWorld::~UWorld() = default;

void UWorld::AddActor(AActor *InActor)
{
    if (InActor == nullptr)
    {
        return;
    }

    Actors.push_back(InActor);
}

void UWorld::AddActors(const TArray<AActor *> &InActors)
{
    if (InActors.empty())
    {
        return;
    }

    Actors.reserve(Actors.size() + InActors.size());
    Actors.insert(Actors.end(), InActors.begin(), InActors.end());
}

void UWorld::RemoveActor(AActor *InActor)
{
    if (InActor == nullptr)
    {
        return;
    }

    for (auto It = Actors.begin(); It != Actors.end(); ++It)
    {
        if (*It == InActor)
        {
            Actors.erase(It);
            return;
        }
    }
}

void UWorld::Clear() 
{ 
    for (AActor *Actor : Actors)
        delete Actor;
    Actors.clear();

    Scene->Primitives.clear();
}

TArray<AActor *> &UWorld::GetActors() { return Actors; }

const TArray<AActor *> &UWorld::GetActors() const { return Actors; }

AActor *UWorld::SpawnActor(UClass *Class, const FVector* Location) 
{ 
    AActor *NewActor = NewObject<AActor>(Class);
    NewActor->SetWorld(this);
    NewActor->PostActorCreated();
    NewActor->GetRootComponent()->RelativeLocation = *Location;    

    AddActor(NewActor);
    return NewActor; 
}

FScene *UWorld::GetScene() const { return Scene; }

uint32 UWorld::RegisterComponent(UPrimitiveComponent* Component)
{
    uint32 Id = NextPickId++;
    PickIdToComponentMap[Id] = Component;
    return Id;
}

UPrimitiveComponent* UWorld::FindComponentByPickId(uint32 PickId)
{
    auto It = PickIdToComponentMap.find(PickId);
    if (It != PickIdToComponentMap.end())
    {
        return It->second;
    }
    return nullptr;
}
