#include "GameFramework/Actor.h"
#include "Class.h"
#include "Object.h"
#include "Runtime/Engine/Public/Components/SceneComponent.h"
#include "Runtime/Engine/Public/Components/StaticMeshComponent.h"
#include "Runtime/Engine/Public/StaticMeshResources.h"
#include "Runtime/Engine/Public/Engine/StaticMesh.h"
#include "Runtime/Engine/Public/EngineGlobals.h"

UClass *AActor::StaticClass()
{
    static UClass ActorClass("AActor", UObject::StaticClass(), sizeof(AActor));
    return &ActorClass;
}


UWorld* AActor::GetWorld() const { return World; }

void AActor::PostActorCreated() 
{
    /** 현재는 Child 없이 RootComponent 만 있다고 가정 */
    UStaticMeshComponent *StaticMeshComp = new UStaticMeshComponent;

    StaticMeshComp->StaticMesh = GTestCube;
    StaticMeshComp->SetOwner(this);

    RootComponent = StaticMeshComp;
    RootComponent->RegisterComponent();
}
