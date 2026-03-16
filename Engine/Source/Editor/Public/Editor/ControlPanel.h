#pragma once
#include "HAL/Platform.h"
#include "Math/Rotator.h"
#include "Math/Vector.h"
#include "UIPanel.h"

class FEditorViewportClient;

class SControlPanel : public SUIPanel
{
  public:
    SControlPanel(FString name);
    ~SControlPanel();

    void Render() override;

    void Update(float deltaTime) override;

    void SetViewportClient(FEditorViewportClient *InEditorViewportClient);

  private:
    const char *items[3] = {"Sphere", "Cube", "Plane"};
    int32       NumberOfSpawnActor = 0;
    const float DragSpeed = 0.2f;
    const int32 Min = 0;
    const int32 Max = 50;

    FString SceneName = "Default";
    bool    bIsOrthogonal = false;

    // Base By
    const float FOVMin = 5.f;
    const float FOVMax = 170.f;
    int32       CurrentItem = 0;

    FEditorViewportClient *EditorViewportClient = nullptr;

    // TODO: Get FOV info from camera
    float FOV = 5.f;
    // TODO: Get Location, rotation info from camera
    FVector  CameraPos;
    FRotator CameraRot;
};
