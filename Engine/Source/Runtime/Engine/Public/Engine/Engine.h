#pragma once

#include "Engine/World.h"

class FEditorViewport;

class FEngine
{
  public:
    FEngine();
    ~FEngine();

    bool Init();
    void Shutdown();

    void Tick(float DeltaTime);
    void Render();

    void ClearWorld();

    UWorld       &GetWorld();
    const UWorld &GetWorld() const;

    FEditorViewport       *GetEditorViewport();
    const FEditorViewport *GetEditorViewport() const;

  private:
    UWorld                World;
    FEditorViewport      *EditorViewport = nullptr;
};