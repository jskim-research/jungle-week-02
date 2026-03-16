#include "Runtime/Engine/Public/Components/ActorComponent.h"
#include "Runtime/Engine/Public/Engine/World.h"
#include "Runtime/Engine/Public/GameFramework/Actor.h"

void UActorComponent::RegisterComponent() 
{ 
	if (!IsRegistered())
	{
        AActor *Owner = GetOwner();
        UWorld *World = Owner->GetWorld();

        if (World == nullptr)
            return;
        
        OnRegister();
        bRegistered = true;
	}
}

void UActorComponent::OnRegister() {}

bool UActorComponent::IsRegistered() const { return bRegistered; }
