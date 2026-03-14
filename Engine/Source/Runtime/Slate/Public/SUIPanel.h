#pragma once
#include "Containers/Array.h"
#include "SUIMaster.h"
#include "Containers/UnrealString.h"

class SUIPanel : public SUIMaster
{
  public:
    explicit SUIPanel(FString name);

    virtual ~SUIPanel() override;

    void Render() override;
    void Update(float deltaTime) override;

    void       RenderChildren();
    void      AddChild(SUIMaster *child);
    void      RemoveChild(SUIMaster *child); // 포인터 비교로 탐색
    SUIMaster *GetChild(const FString &name) const;

    void SetSize(float sizeX, float sizeY); // {0,0} 이면 ImGui auto-fit
    void SetPadding(float padding);

  protected:
    TArray<SUIMaster *> Children;
    float              SizeX = 0.f;
    float              SizeY = 0.f;
    float              Padding = 8.f;
};
