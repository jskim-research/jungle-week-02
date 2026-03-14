#pragma once
#include "Runtime/Slate/Public/UIMaster.h"
#include <functional> // std::function

class SUIButton : public SUIMaster
{
  public:
    SUIButton(const FString name);
    virtual ~SUIButton() override;

    void SetText(const char *fmt, ...);
    void Render() override;

    // 버튼 클릭 시 호출할 콜백
    std::function<void()> OnClicked;

  private:
    FString Text;
};