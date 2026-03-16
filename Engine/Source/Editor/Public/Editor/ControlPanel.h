#pragma once
#include "UIPanel.h"
#include "Math/Vector.h"
#include "HAL/Platform.h"


class SControlPanel : public SUIPanel
{
  public:
    SControlPanel(FString name);
    ~SControlPanel();

    void Render() override;

    void Update(float deltaTime) override;

  private:
    FString     SceneName = "Default";
    bool        bIsOrthogonal = false;
    const float FOVMin = 0.f;
    const float FOVMax = 180.f;
    int32       CurrentItem = 0;

    // Temp Value, Get FOV info from camera
    float FOV = 60.f;
    // Temp Code, Get Location, rotation info from camera,
    FVector CameraPos;
    FVector CameraRot;
};
