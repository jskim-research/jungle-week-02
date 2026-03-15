#pragma once

#include "EditorViewportClient.h"
#include "Engine/World.h"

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

    FEditorViewportClient       &GetEditorViewportClient();
    const FEditorViewportClient &GetEditorViewportClient() const;

  private:
    UWorld                World;
    FEditorViewportClient EditorViewportClient;
};