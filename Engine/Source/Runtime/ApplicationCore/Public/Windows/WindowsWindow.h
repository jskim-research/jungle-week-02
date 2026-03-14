#pragma once

#include <Windows.h>
#include <cstdint>

class FWindowsWindow
{
  public:
    FWindowsWindow() = default;
    ~FWindowsWindow() = default;

    bool Create(HINSTANCE InInstance, const wchar_t *InTitle, int32_t InWidth, int32_t InHeight);

    void Destroy();

    void Show();
    void Hide();

    HWND GetHWnd() const { return HWnd; }

    int32_t GetWidth() const { return Width; }

    int32_t GetHeight() const { return Height; }

  private:
    HWND    HWnd = nullptr;
    int32_t Width = 0;
    int32_t Height = 0;
};