#pragma once
#include "Runtime/Slate/Public/SUIMaster.h"

class SUIText : public SUIMaster
{
  public:
    SUIText(const FString name);
    virtual ~SUIText() override;

    void SetText(const char *fmt, ...);
    void Render() override;

  private:
    FString Text;
};
