#include "Math/Rotator.h"
#include "Math/Vector.h"

class UWorld;

class FEditorViewportClient
{
  public:
    UWorld *World = nullptr;

    FVector  ViewLocation;
    FRotator ViewRotation;
    float    FOV = 60.0f;

  public:
    void Tick(float DeltaTime);
    void InputKey();
    void InputAxis();
    void Draw();
    void SetWorld(UWorld *InWorld);
};