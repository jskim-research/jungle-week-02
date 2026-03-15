#pragma once
#include "Runtime/Slate/Public/UIMaster.h"
#include "Containers/Array.h"
#include "HAL/Platform.h"

class SUICombo : public SUIMaster
{
  public:
    SUICombo(const FString& name, const TArray<FString>& items);
    ~SUICombo();

    void Render() override;

    int32 GetCurrentItem() const { return CurrentIndex; }

 private:
   TArray<FString> Items;
   int32         CurrentIndex = 0;
};
