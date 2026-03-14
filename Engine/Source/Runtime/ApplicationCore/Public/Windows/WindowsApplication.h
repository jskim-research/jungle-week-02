#pragma once

#include "GenericPlatform/GenericApplication.h"
#include "GenericPlatform/GenericApplicationMessageHandler.h"
#include "HAL/Platform.h"
#include "Windows/WindowsWindow.h"
#include <Windows.h>
#include <cstdint>

class FWindowsApplication : public FGenericApplication
{
  public:
    FWindowsApplication();
    virtual ~FWindowsApplication() override;

    static FWindowsApplication *Create();

    virtual void SetMessageHandler(FGenericApplicationMessageHandler *InMessageHandler) override;
    virtual FGenericApplicationMessageHandler *GetMessageHandler() const override;

    virtual bool CreateApplicationWindow(const wchar_t *InTitle, int32 InWidth,
                                         int32 InHeight) override;

    virtual void DestroyApplicationWindow() override;

    virtual void PumpMessages() override;

    virtual void ShowWindow() override;
    virtual void HideWindow() override;

    virtual void *GetNativeWindowHandle() const override;

    LRESULT ProcessMessage(HWND InHWnd, UINT InMessage, WPARAM InWParam, LPARAM InLParam);

    FWindowsWindow &GetWindow() { return Window; }

    const FWindowsWindow &GetWindow() const { return Window; }

  private:
    EKey TranslateKey(WPARAM InWParam, LPARAM InLParam) const;
    EKey TranslateMouseButton(UINT InMessage) const;

    bool HandleKeyDown(WPARAM InWParam, LPARAM InLParam);
    bool HandleKeyUp(WPARAM InWParam, LPARAM InLParam);

    bool HandleMouseDown(UINT InMessage, WPARAM InWParam, LPARAM InLParam);
    bool HandleMouseUp(UINT InMessage, WPARAM InWParam, LPARAM InLParam);
    bool HandleMouseDoubleClick(UINT InMessage, WPARAM InWParam, LPARAM InLParam);
    bool HandleMouseMove(WPARAM InWParam, LPARAM InLParam);
    bool HandleMouseWheel(WPARAM InWParam, LPARAM InLParam);

    bool HandleSizeChanged(WPARAM InWParam, LPARAM InLParam);
    bool HandleActivate(WPARAM InWParam, LPARAM InLParam);

  private:
    HINSTANCE                          InstanceHandle = nullptr;
    FWindowsWindow                     Window;
    FGenericApplicationMessageHandler *MessageHandler = nullptr;

    int32 LastMouseX = 0;
    int32 LastMouseY = 0;
};