#pragma once
#include "Containers/Array.h"
#include "UIMaster.h"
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
    void      RemoveChild(SUIMaster *child); //  񱳷 Ž
    SUIMaster *GetChild(const FString &name) const;

    void SetSize(float sizeX, float sizeY); // {0,0} ̸ ImGui auto-fit
    void SetPadding(float padding);

  protected:
    TArray<SUIMaster *> Children;
    float              SizeX = 0.f;
    float              SizeY = 0.f;
    float              Padding = 8.f;
};
