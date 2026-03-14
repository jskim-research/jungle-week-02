#pragma once
#include "Runtime/Slate/Public/SUIMaster.h"

class SUISeparator : public SUIMaster
{
  public:
    SUISeparator(const FString &name);
    ~SUISeparator();

    void Render() override;
};
