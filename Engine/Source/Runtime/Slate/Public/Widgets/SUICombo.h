#pragma once
#include "Runtime/Slate/Public/SUIMaster.h"
class SUICombo : public SUIMaster
{
  public:
    SUICombo(const FString& name, const char* items);
    ~SUICombo();

    void Render() override;

    int  GetCurrentItem() const { return CurrentItem; }

 private:
    const char *Items = nullptr;
   int         CurrentItem;
};
