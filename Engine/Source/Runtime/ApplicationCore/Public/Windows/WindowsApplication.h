#pragma once

#include "GenericPlatform/GenericApplication.h"

class FGenericApplicationMessageHandler;
class FWindowsApplicationImpl;

class FWindowsApplication : public FGenericApplication
{
  public:
    FWindowsApplication();
    ~FWindowsApplication() override;

    static FWindowsApplication *Create();

    void SetMessageHandler(FGenericApplicationMessageHandler *InMessageHandler) override;
    FGenericApplicationMessageHandler *GetMessageHandler() const override;

    bool CreateApplicationWindow(const wchar_t *InTitle, int32 InWidth, int32 InHeight) override;
    void DestroyApplicationWindow() override;

    void PumpMessages() override;

    void ShowWindow() override;
    void HideWindow() override;

    void *GetNativeWindowHandle() const override;

  private:
    FWindowsApplicationImpl *Impl = nullptr;
};