#include "WindowsApplicationImpl.h"

FWindowsApplicationImpl *FWindowsApplicationImpl::GApplication = nullptr;

/**
 * Create a Windows application.
 */
FWindowsApplication::FWindowsApplication() : Impl(new FWindowsApplicationImpl()) {}

/**
 * Destroy the Windows application.
 */
FWindowsApplication::~FWindowsApplication()
{
    delete Impl;
    Impl = nullptr;
}

/**
 * Create a Windows application instance.
 *
 * @return A new Windows application instance.
 */
FWindowsApplication *FWindowsApplication::Create() { return new FWindowsApplication(); }

/**
 * Set the message handler.
 *
 * @param InMessageHandler The message handler to set.
 */
void FWindowsApplication::SetMessageHandler(FGenericApplicationMessageHandler *InMessageHandler)
{
    Impl->SetMessageHandler(InMessageHandler);
}

/**
 * Get the message handler.
 *
 * @return The current message handler.
 */
FGenericApplicationMessageHandler *FWindowsApplication::GetMessageHandler() const
{
    return Impl->GetMessageHandler();
}

/**
 * Create the application window.
 *
 * @param InTitle The window title.
 * @param InWidth The window width.
 * @param InHeight The window height.
 * @return true if the window was created, otherwise false.
 */
bool FWindowsApplication::CreateApplicationWindow(const wchar_t *InTitle, int32 InWidth,
                                                  int32 InHeight)
{
    return Impl->CreateApplicationWindow(InTitle, InWidth, InHeight);
}

/**
 * Destroy the application window.
 */
void FWindowsApplication::DestroyApplicationWindow() { Impl->DestroyApplicationWindow(); }

/**
 * Process all pending window messages.
 */
void FWindowsApplication::PumpMessages() { Impl->PumpMessages(); }

/**
 * Show the application window.
 */
void FWindowsApplication::ShowWindow() { Impl->ShowWindow(); }

/**
 * Hide the application window.
 */
void FWindowsApplication::HideWindow() { Impl->HideWindow(); }

/**
 * Get the native window handle.
 *
 * @return The native window handle.
 */
void *FWindowsApplication::GetNativeWindowHandle() const { return Impl->GetNativeWindowHandle(); }