#pragma once

#include "EditorViewportClient.h"
#include "Engine/World.h"
#include "SceneRawData.h"

class FEngine
{
  public:
    FEngine();
    ~FEngine();

    bool Init();
    void Shutdown();

    void Tick(float DeltaTime);
    void Render();

    bool LoadSceneFromFile(const FString &FilePath);
    bool ApplySceneRawData(const SceneRawData &InScene);
    bool BuildSceneRawData(SceneRawData &OutScene) const;
    void ClearWorld();

    UWorld       &GetWorld();
    const UWorld &GetWorld() const;

    FEditorViewportClient       &GetEditorViewportClient();
    const FEditorViewportClient &GetEditorViewportClient() const;

  private:
    UWorld                World;
    FEditorViewportClient EditorViewportClient;
};