#include "Containers/Array.h"
#include "Object.h"

class UActorComponent;
class USceneComponent;

class AActor : public UObject
{
  public:
    USceneComponent          *RootComponent;
    TArray<UActorComponent *> Components;
};