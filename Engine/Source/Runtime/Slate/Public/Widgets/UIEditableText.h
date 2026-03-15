#pragma once
#include "Runtime/Slate/Public/UIMaster.h"
#include <functional>
#include <string>

class SUIEditableText : public SUIMaster
{
  public:
    SUIEditableText(const FString name);
    virtual ~SUIEditableText() override;

    void           SetText(const char *fmt, ...);
    const FString &GetText() const { return Text; }

    void Render() override;
    void SetSize(float InSize) { Size = InSize; }

  private:
    FString Text;
    char    Buffer[1024]; // ImGui 입력용 버퍼
    float   Size = 50.f;
};