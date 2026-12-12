#include "Core/Input.h"
#include "Core/Logger.h"
#include "Core/Window.h"

#include "Core/Events.h"
#include "Core/Memory.h"
#include "Platform/Platform.h"
#include "Platform/Win32/Win32Common.h"
#include "imgui.h"
#include "imgui_impl_win32.h"
#include <Windowsx.h>

struct PlatformWindow
{
    HWND hwnd;
    int clientWidth;
    int clientHeight;
    bool32 shouldClose;
    CursorMode cursorMode;
    Window* base;
};

static constexpr KeyCode ConvertVK(WPARAM code)
{
    // TODO: make sure this converts properly when I add more keys
    return static_cast<KeyCode>(code);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = 0;
    PlatformWindow* window = reinterpret_cast<PlatformWindow*>(
        GetWindowLongPtrA(hwnd, GWLP_USERDATA));

    extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
        HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

    if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam))
        return true;

    switch (uMsg)
    {
    case WM_CREATE: {
        LPCREATESTRUCT createStruct = reinterpret_cast<LPCREATESTRUCT>(lParam);
        window =
            reinterpret_cast<PlatformWindow*>(createStruct->lpCreateParams);
        SetWindowLongPtrA(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(window));
        gEventSystem.QueueFocusEvent(true);
    }
    break;
    case WM_SETFOCUS: {
        if (window->cursorMode == CursorMode::Hidden)
            Platform::GrabCursor(true);
    }
    break;
    case WM_KILLFOCUS: {
        Platform::GrabCursor(false);
    }
    break;
    case WM_CLOSE: {
        gEventSystem.QueueQuitEvent();
    }
    break;
    case WM_DESTROY: {
        PostQuitMessage(0);
    }
    break;
    case WM_SIZE: {
        const UINT width = LOWORD(lParam);
        const UINT height = HIWORD(lParam);
        window->clientWidth = width;
        window->clientHeight = height;
    }
    break;
    case WM_EXITSIZEMOVE: {
        gEventSystem.QueueResizeEvent(window->clientWidth,
                                      window->clientHeight);
    }
    break;
    case WM_INPUT: {
        UINT size;
        if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT,
                            nullptr, &size,
                            sizeof(RAWINPUTHEADER)) == static_cast<UINT>(-1))
        {
            LOG_ERROR("Failed to get raw input data");
            break;
        }
        ArenaScope scope{gMemorySystem.GetScratch()};
        void* buf = scope.Allocate(size);
        if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, buf,
                            &size, sizeof(RAWINPUTHEADER)) != size)
        {
            LOG_ERROR("Raw input read error");
            break;
        }
        const RAWINPUT& input = *reinterpret_cast<const RAWINPUT*>(buf);
        if (input.header.dwType == RIM_TYPEMOUSE)
        {
            const RAWMOUSE& mouse = input.data.mouse;
            const LONG dx = mouse.lLastX;
            const LONG dy = mouse.lLastY;
            if (dx != 0 || dy != 0)
                gEventSystem.QueueMouseMoveEvent(dx, dy);
            if (mouse.usButtonFlags & RI_MOUSE_BUTTON_1_DOWN)
                gEventSystem.QueueKeyEvent(KeyCode::LMouse, KeyState::Pressed);
            if (mouse.usButtonFlags & RI_MOUSE_BUTTON_1_UP)
                gEventSystem.QueueKeyEvent(KeyCode::LMouse, KeyState::Released);
            if (mouse.usButtonFlags & RI_MOUSE_BUTTON_2_DOWN)
                gEventSystem.QueueKeyEvent(KeyCode::RMouse, KeyState::Pressed);
            if (mouse.usButtonFlags & RI_MOUSE_BUTTON_2_UP)
                gEventSystem.QueueKeyEvent(KeyCode::RMouse, KeyState::Released);
        }
    }
    break;
    case WM_KEYDOWN: {
        gEventSystem.QueueKeyEvent(ConvertVK(wParam), KeyState::Pressed);
    }
    break;
    case WM_KEYUP: {
        gEventSystem.QueueKeyEvent(ConvertVK(wParam), KeyState::Released);
    }
    break;
    default: result = DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return result;
}

void Window::Init(const char* title, int width, int height,
                  DisplayMode displayMode)
{
    mImpl = new (AllocTag::Permanent) PlatformWindow;
    mImpl->cursorMode = CursorMode::Visible;
    WNDCLASSA wndClass{};
    wndClass.lpszClassName = "Basic Window Class";
    wndClass.hInstance = gWin32.hInstance;
    wndClass.lpfnWndProc = WindowProc;
    wndClass.style = CS_HREDRAW | CS_VREDRAW;

    RegisterClassA(&wndClass);

    DWORD style = WS_VISIBLE;
    if (displayMode == DisplayMode::BorderlessFullscreen)
    {
        style |= WS_POPUP;
    }
    else if (displayMode == DisplayMode::Windowed)
    {
        style |= WS_OVERLAPPEDWINDOW;
    }

    RectInt displayRect{.x = 0, .y = 0, .width = width, .height = height};
    if (width == 0 || height == 0)
        displayRect = Platform::GetPreferredDisplayRect();

    mImpl->hwnd =
        CreateWindowExA(0, "Basic Window Class", title, style, displayRect.x,
                        displayRect.y, displayRect.width, displayRect.height,
                        nullptr, nullptr, gWin32.hInstance, mImpl);

    // Just mouse for now
    const RAWINPUTDEVICE devices[] = {{.usUsagePage = 0x01,
                                       .usUsage = 0x02,
                                       .dwFlags = 0,
                                       .hwndTarget = mImpl->hwnd}};

    if (!RegisterRawInputDevices(devices, 1, sizeof(devices[0])))
    {
        LOG_ERROR("Failed to register raw input");
    }

    RECT rect;
    GetClientRect(mImpl->hwnd, &rect);

    mImpl->clientWidth = rect.right - rect.left;
    mImpl->clientHeight = rect.bottom - rect.top;
    gWin32.mainHwnd = mImpl->hwnd;
}

void Window::Shutdown()
{
    DestroyWindow(mImpl->hwnd);
}

int Window::GetClientWidth() const
{
    return mImpl->clientWidth;
}

int Window::GetClientHeight() const
{
    return mImpl->clientHeight;
}

bool Window::ShouldClose() const
{
    return mImpl->shouldClose;
}

void* Window::GetNativeHandle() const
{
    return mImpl->hwnd;
}

void Window::SetCaption(const char* str)
{
    SetWindowTextA(mImpl->hwnd, str);
}

void Window::SetCursorMode(CursorMode mode)
{
    mImpl->cursorMode = mode;

    Platform::GrabCursor(mode == CursorMode::Hidden ? true : false);
}
