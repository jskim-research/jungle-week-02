#include "GenericPlatform/GenericApplicationMessageHandler.h"
#include "Input/InputCoreTypes.h"
#include "Input/InputEvents.h"
#include "Windows/WindowsApplication.h"
#include "Windows/WindowsWindow.h"
#include <Windows.h>
#include <Windowsx.h>
#include "Runtime/Core/CoreGlobals.h"

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

class FWindowsApplicationImpl
{
  public:
    /**
     * Initialize the application implementation.
     */
    FWindowsApplicationImpl()
    {
        InstanceHandle = GetModuleHandleW(nullptr);
        GApplication = this;
    }

    /**
     * Destroy the application implementation.
     */
    ~FWindowsApplicationImpl()
    {
        DestroyApplicationWindow();

        if (GApplication == this)
        {
            GApplication = nullptr;
        }
    }

    /**
     * Set the message handler.
     *
     * @param InMessageHandler The message handler to set.
     */
    void SetMessageHandler(FGenericApplicationMessageHandler *InMessageHandler)
    {
        MessageHandler = InMessageHandler;
    }

    /**
     * Get the message handler.
     *
     * @return The current message handler.
     */
    FGenericApplicationMessageHandler *GetMessageHandler() const { return MessageHandler; }

    /**
     * Create the application window.
     *
     * @param InTitle The window title.
     * @param InWidth The window width.
     * @param InHeight The window height.
     * @return true if the window was created, otherwise false.
     */
    bool CreateApplicationWindow(const wchar_t *InTitle, int32 InWidth, int32 InHeight)
    {
        return Window.Create(InstanceHandle, InTitle, InWidth, InHeight);
    }

    /**
     * Destroy the application window.
     */
    void DestroyApplicationWindow() { Window.Destroy(); }

    /**
     * Process all pending window messages.
     */
    void PumpMessages()
    {
        MSG Message;
        while (PeekMessageW(&Message, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&Message);
            DispatchMessageW(&Message);
        }
    }

    /**
     * Show the application window.
     */
    void ShowWindow() { Window.Show(); }

    /**
     * Hide the application window.
     */
    void HideWindow() { Window.Hide(); }

    /**
     * Get the native window handle.
     *
     * @return The native window handle.
     */
    void *GetNativeWindowHandle() const { return Window.GetHWnd(); }

    /**
     * Process a window message.
     *
     * @param InHWnd The window handle.
     * @param InMessage The window message.
     * @param InWParam The message wparam.
     * @param InLParam The message lparam.
     * @return The message result.
     */
    LRESULT ProcessMessage(HWND InHWnd, UINT InMessage, WPARAM InWParam, LPARAM InLParam)
    {
        switch (InMessage)
        {
        case WM_CLOSE:
        {
            GIsRequestingExit = true;
            const bool bHandled =
                (MessageHandler != nullptr) ? MessageHandler->OnWindowClose() : false;
            if (!bHandled)
            {
                DestroyApplicationWindow();
            }
            return 0;
        }

        case WM_DESTROY:
        {
            PostQuitMessage(0);
            return 0;
        }

        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
        {
            if (HandleKeyDown(InWParam, InLParam))
            {
                return 0;
            }
            break;
        }

        case WM_KEYUP:
        case WM_SYSKEYUP:
        {
            if (HandleKeyUp(InWParam, InLParam))
            {
                return 0;
            }
            break;
        }

        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
        {
            if (HandleMouseDown(InMessage, InWParam, InLParam))
            {
                return 0;
            }
            break;
        }

        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
        case WM_MBUTTONUP:
        {
            if (HandleMouseUp(InMessage, InWParam, InLParam))
            {
                return 0;
            }
            break;
        }

        case WM_LBUTTONDBLCLK:
        case WM_RBUTTONDBLCLK:
        case WM_MBUTTONDBLCLK:
        {
            if (HandleMouseDoubleClick(InMessage, InWParam, InLParam))
            {
                return 0;
            }
            break;
        }

        case WM_MOUSEMOVE:
        {
            if (HandleMouseMove(InWParam, InLParam))
            {
                return 0;
            }
            break;
        }

        case WM_MOUSEWHEEL:
        {
            if (HandleMouseWheel(InWParam, InLParam))
            {
                return 0;
            }
            break;
        }

        case WM_SIZE:
        {
            if (HandleSizeChanged(InWParam, InLParam))
            {
                return 0;
            }
            break;
        }

        case WM_ACTIVATE:
        {
            if (HandleActivate(InWParam, InLParam))
            {
                return 0;
            }
            break;
        }

        case WM_QUIT:
            GIsRequestingExit = true;
            break;

        default:
            break;
        }

        return DefWindowProcW(InHWnd, InMessage, InWParam, InLParam);
    }

  private:
    /**
     * Forward window messages to the application instance.
     *
     * @param HWnd The window handle.
     * @param Message The window message.
     * @param WParam The message wparam.
     * @param LParam The message lparam.
     * @return The message result.
     */
    static LRESULT CALLBACK AppWndProc(HWND HWnd, UINT Message, WPARAM WParam, LPARAM LParam)
    {
        if (ImGui_ImplWin32_WndProcHandler(HWnd, Message, WParam, LParam))
        {
            return true;
        }

        if (GApplication != nullptr)
        {
            return GApplication->ProcessMessage(HWnd, Message, WParam, LParam);
        }

        return DefWindowProcW(HWnd, Message, WParam, LParam);
    }

    /**
     * Translate a Windows key to an engine key.
     *
     * @param InWParam The message wparam.
     * @param InLParam The message lparam.
     * @return The translated key.
     */
    EKey TranslateKey(WPARAM InWParam, LPARAM InLParam) const
    {
        switch (InWParam)
        {
        case VK_BACK:
            return EKey::BackSpace;
        case VK_TAB:
            return EKey::Tab;
        case VK_RETURN:
            return EKey::Enter;
        case VK_ESCAPE:
            return EKey::Escape;
        case VK_SPACE:
            return EKey::SpaceBar;

        case VK_UP:
            return EKey::Up;
        case VK_DOWN:
            return EKey::Down;
        case VK_LEFT:
            return EKey::Left;
        case VK_RIGHT:
            return EKey::Right;

        case VK_DELETE:
            return EKey::DeleteKey;

        case VK_SHIFT:
        {
            const UINT ScanCode = (InLParam & 0x00ff0000) >> 16;
            const UINT VirtualKey = MapVirtualKeyW(ScanCode, MAPVK_VSC_TO_VK_EX);
            return (VirtualKey == VK_RSHIFT) ? EKey::RightShift : EKey::LeftShift;
        }

        case VK_CONTROL:
        {
            const bool bExtended = (InLParam & 0x01000000) != 0;
            return bExtended ? EKey::RightControl : EKey::LeftControl;
        }

        case VK_MENU:
        {
            const bool bExtended = (InLParam & 0x01000000) != 0;
            return bExtended ? EKey::RightAlt : EKey::LeftAlt;
        }

        case 'A':
            return EKey::A;
        case 'B':
            return EKey::B;
        case 'C':
            return EKey::C;
        case 'D':
            return EKey::D;
        case 'E':
            return EKey::E;
        case 'F':
            return EKey::F;
        case 'G':
            return EKey::G;
        case 'H':
            return EKey::H;
        case 'I':
            return EKey::I;
        case 'J':
            return EKey::J;
        case 'K':
            return EKey::K;
        case 'L':
            return EKey::L;
        case 'M':
            return EKey::M;
        case 'N':
            return EKey::N;
        case 'O':
            return EKey::O;
        case 'P':
            return EKey::P;
        case 'Q':
            return EKey::Q;
        case 'R':
            return EKey::R;
        case 'S':
            return EKey::S;
        case 'T':
            return EKey::T;
        case 'U':
            return EKey::U;
        case 'V':
            return EKey::V;
        case 'W':
            return EKey::W;
        case 'X':
            return EKey::X;
        case 'Y':
            return EKey::Y;
        case 'Z':
            return EKey::Z;

        default:
            break;
        }

        return EKey::Invalid;
    }

    /**
     * Translate a mouse message to a mouse button.
     *
     * @param InMessage The window message.
     * @return The translated mouse button.
     */
    EKey TranslateMouseButton(UINT InMessage) const
    {
        switch (InMessage)
        {
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_LBUTTONDBLCLK:
            return EKey::LeftMouseButton;

        case WM_RBUTTONDOWN:
        case WM_RBUTTONUP:
        case WM_RBUTTONDBLCLK:
            return EKey::RightMouseButton;

        case WM_MBUTTONDOWN:
        case WM_MBUTTONUP:
        case WM_MBUTTONDBLCLK:
            return EKey::MiddleMouseButton;

        default:
            break;
        }

        return EKey::Invalid;
    }

    /**
     * Handle a key down message.
     *
     * @param InWParam The message wparam.
     * @param InLParam The message lparam.
     * @return true if the message was handled, otherwise false.
     */
    bool HandleKeyDown(WPARAM InWParam, LPARAM InLParam)
    {
        if (MessageHandler == nullptr)
        {
            return false;
        }

        FKeyEvent KeyEvent;
        KeyEvent.Key = TranslateKey(InWParam, InLParam);
        KeyEvent.bIsRepeat = (InLParam & 0x40000000) != 0;

        if (KeyEvent.Key == EKey::Invalid)
        {
            return false;
        }

        return MessageHandler->OnKeyDown(KeyEvent);
    }

    /**
     * Handle a key up message.
     *
     * @param InWParam The message wparam.
     * @param InLParam The message lparam.
     * @return true if the message was handled, otherwise false.
     */
    bool HandleKeyUp(WPARAM InWParam, LPARAM InLParam)
    {
        if (MessageHandler == nullptr)
        {
            return false;
        }

        FKeyEvent KeyEvent;
        KeyEvent.Key = TranslateKey(InWParam, InLParam);
        KeyEvent.bIsRepeat = false;

        if (KeyEvent.Key == EKey::Invalid)
        {
            return false;
        }

        return MessageHandler->OnKeyUp(KeyEvent);
    }

    /**
     * Handle a mouse button down message.
     *
     * @param InMessage The window message.
     * @param InWParam The message wparam.
     * @param InLParam The message lparam.
     * @return true if the message was handled, otherwise false.
     */
    bool HandleMouseDown(UINT InMessage, WPARAM InWParam, LPARAM InLParam)
    {
        if (MessageHandler == nullptr)
        {
            return false;
        }

        SetCapture(Window.GetHWnd());

        const int32 MouseX = GET_X_LPARAM(InLParam);
        const int32 MouseY = GET_Y_LPARAM(InLParam);

        FPointerEvent MouseEvent;
        MouseEvent.X = MouseX;
        MouseEvent.Y = MouseY;
        MouseEvent.DeltaX = MouseX - LastMouseX;
        MouseEvent.DeltaY = MouseY - LastMouseY;
        MouseEvent.MouseButton = TranslateMouseButton(InMessage);

        LastMouseX = MouseX;
        LastMouseY = MouseY;

        return MessageHandler->OnMouseDown(MouseEvent);
    }

    /**
     * Handle a mouse button up message.
     *
     * @param InMessage The window message.
     * @param InWParam The message wparam.
     * @param InLParam The message lparam.
     * @return true if the message was handled, otherwise false.
     */
    bool HandleMouseUp(UINT InMessage, WPARAM InWParam, LPARAM InLParam)
    {
        if (MessageHandler == nullptr)
        {
            return false;
        }

        ReleaseCapture();

        const int32 MouseX = GET_X_LPARAM(InLParam);
        const int32 MouseY = GET_Y_LPARAM(InLParam);

        FPointerEvent MouseEvent;
        MouseEvent.X = MouseX;
        MouseEvent.Y = MouseY;
        MouseEvent.DeltaX = MouseX - LastMouseX;
        MouseEvent.DeltaY = MouseY - LastMouseY;
        MouseEvent.MouseButton = TranslateMouseButton(InMessage);

        LastMouseX = MouseX;
        LastMouseY = MouseY;

        return MessageHandler->OnMouseUp(MouseEvent);
    }

    /**
     * Handle a mouse double click message.
     *
     * @param InMessage The window message.
     * @param InWParam The message wparam.
     * @param InLParam The message lparam.
     * @return true if the message was handled, otherwise false.
     */
    bool HandleMouseDoubleClick(UINT InMessage, WPARAM InWParam, LPARAM InLParam)
    {
        if (MessageHandler == nullptr)
        {
            return false;
        }

        const int32 MouseX = GET_X_LPARAM(InLParam);
        const int32 MouseY = GET_Y_LPARAM(InLParam);

        FPointerEvent MouseEvent;
        MouseEvent.X = MouseX;
        MouseEvent.Y = MouseY;
        MouseEvent.DeltaX = MouseX - LastMouseX;
        MouseEvent.DeltaY = MouseY - LastMouseY;
        MouseEvent.MouseButton = TranslateMouseButton(InMessage);

        LastMouseX = MouseX;
        LastMouseY = MouseY;

        return MessageHandler->OnMouseDoubleClick(MouseEvent);
    }

    /**
     * Handle a mouse move message.
     *
     * @param InWParam The message wparam.
     * @param InLParam The message lparam.
     * @return true if the message was handled, otherwise false.
     */
    bool HandleMouseMove(WPARAM InWParam, LPARAM InLParam)
    {
        if (MessageHandler == nullptr)
        {
            return false;
        }

        const int32 MouseX = GET_X_LPARAM(InLParam);
        const int32 MouseY = GET_Y_LPARAM(InLParam);

        FPointerEvent MouseEvent;
        MouseEvent.X = MouseX;
        MouseEvent.Y = MouseY;
        MouseEvent.DeltaX = MouseX - LastMouseX;
        MouseEvent.DeltaY = MouseY - LastMouseY;
        MouseEvent.MouseButton = EKey::Invalid;

        LastMouseX = MouseX;
        LastMouseY = MouseY;

        return MessageHandler->OnMouseMove(MouseEvent);
    }

    /**
     * Handle a mouse wheel message.
     *
     * @param InWParam The message wparam.
     * @param InLParam The message lparam.
     * @return true if the message was handled, otherwise false.
     */
    bool HandleMouseWheel(WPARAM InWParam, LPARAM InLParam)
    {
        if (MessageHandler == nullptr)
        {
            return false;
        }

        POINT Point;
        Point.x = GET_X_LPARAM(InLParam);
        Point.y = GET_Y_LPARAM(InLParam);
        ScreenToClient(Window.GetHWnd(), &Point);

        FMouseWheelEvent WheelEvent;
        WheelEvent.WheelDelta =
            static_cast<float>(GET_WHEEL_DELTA_WPARAM(InWParam)) / static_cast<float>(WHEEL_DELTA);
        WheelEvent.X = static_cast<int32>(Point.x);
        WheelEvent.Y = static_cast<int32>(Point.y);

        return MessageHandler->OnMouseWheel(WheelEvent);
    }

    /**
     * Handle a window size change message.
     *
     * @param InWParam The message wparam.
     * @param InLParam The message lparam.
     * @return true if the message was handled, otherwise false.
     */
    bool HandleSizeChanged(WPARAM InWParam, LPARAM InLParam)
    {
        if (MessageHandler == nullptr)
        {
            return false;
        }

        const int32 Width = LOWORD(InLParam);
        const int32 Height = HIWORD(InLParam);

        return MessageHandler->OnWindowResized(Width, Height);
    }

    /**
     * Handle a window activation message.
     *
     * @param InWParam The message wparam.
     * @param InLParam The message lparam.
     * @return true if the message was handled, otherwise false.
     */
    bool HandleActivate(WPARAM InWParam, LPARAM InLParam)
    {
        if (MessageHandler == nullptr)
        {
            return false;
        }

        const bool bActive = (LOWORD(InWParam) != WA_INACTIVE);
        return bActive ? MessageHandler->OnWindowActivated()
                       : MessageHandler->OnWindowDeactivated();
    }

  public:
    static FWindowsApplicationImpl *GApplication;

    HINSTANCE                          InstanceHandle = nullptr;
    FWindowsWindow                     Window;
    FGenericApplicationMessageHandler *MessageHandler = nullptr;

    int32 LastMouseX = 0;
    int32 LastMouseY = 0;

    friend class FWindowsWindow;
};
