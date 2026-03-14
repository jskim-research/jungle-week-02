#pragma once

#include <cstdint>

class FGenericApplicationMessageHandler;

class FGenericApplication
{
  public:
    virtual ~FGenericApplication() = default;

    virtual void SetMessageHandler(FGenericApplicationMessageHandler *InMessageHandler) = 0;
    virtual FGenericApplicationMessageHandler *GetMessageHandler() const = 0;

    virtual bool CreateApplicationWindow(const wchar_t *InTitle, int32_t InWidth,
                                         int32_t InHeight) = 0;

    virtual void DestroyApplicationWindow() = 0;

    virtual void PumpMessages() = 0;

    virtual void ShowWindow() = 0;
    virtual void HideWindow() = 0;

    virtual void *GetNativeWindowHandle() const = 0;
};