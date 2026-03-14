#pragma once
#include "Runtime/Slate/Public/UIMaster.h"
#include <functional>

class SUICheckbox : public SUIMaster
{
  public:
    SUICheckbox(const FString name);
    virtual ~SUICheckbox() override;

    void SetChecked(bool value) { bChecked = value; }
    bool IsChecked() const { return bChecked; }

    // 체크 상태 변경 시 호출
    std::function<void(bool)> OnCheckedChanged;

    void Render() override;

  private:
    bool bChecked = false;
};