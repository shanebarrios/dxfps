#include "Window.h"
#include "Input.h"

#include "Win32Common.h"
#include "Events.h"
#include "Platform.h"
#include <Windowsx.h>
#include "Memory.h"

struct PlatformWindow
{
    HWND hwnd;
    int clientWidth;
    int clientHeight;
    bool shouldClose;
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
    switch (uMsg)
    {
    case WM_CREATE: {
        LPCREATESTRUCT createStruct = reinterpret_cast<LPCREATESTRUCT>(lParam);
        window =
            reinterpret_cast<PlatformWindow*>(createStruct->lpCreateParams);
        SetWindowLongPtrA(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(window));
        QueueFocusEvent(true);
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
        QueueQuitEvent();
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

        QueueResizeEvent(width, height);
    }
    break;
    case WM_INPUT: {
        UINT size;
        if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT,
                            nullptr, &size,
                            sizeof(RAWINPUTHEADER)) == static_cast<UINT>(-1))
        {
            Platform::DebugPrintf("Failed to get raw input data\n");
            break;
        }
        ArenaScope scope{gSingleFrameAllocator};
        void* buf = scope.Allocate(size);
        if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, buf,
                            &size, sizeof(RAWINPUTHEADER)) != size)
        {
            Platform::DebugPrintf("Raw input read error\n");
            break;
        }
        const RAWINPUT& input = *reinterpret_cast<const RAWINPUT*>(buf);
        if (input.header.dwType == RIM_TYPEMOUSE)
        {
            const RAWMOUSE& mouse = input.data.mouse;
            const LONG dx = mouse.lLastX;
            const LONG dy = mouse.lLastY;
            if (dx != 0 || dy != 0)
                QueueMouseMoveEvent(dx, dy);
            if (mouse.usButtonFlags & RI_MOUSE_BUTTON_1_DOWN)
                QueueKeyEvent(KeyCode::LMouse, KeyState::Pressed);
            if (mouse.usButtonFlags & RI_MOUSE_BUTTON_1_UP)
                QueueKeyEvent(KeyCode::LMouse, KeyState::Released);
            if (mouse.usButtonFlags & RI_MOUSE_BUTTON_2_DOWN)
                QueueKeyEvent(KeyCode::RMouse, KeyState::Pressed);
            if (mouse.usButtonFlags & RI_MOUSE_BUTTON_2_UP)
                QueueKeyEvent(KeyCode::RMouse, KeyState::Released);
        }
    }
    break;
    case WM_KEYDOWN: {
        QueueKeyEvent(ConvertVK(wParam), KeyState::Pressed);
    }
    break;
    case WM_KEYUP: {
        QueueKeyEvent(ConvertVK(wParam), KeyState::Released);
    }
    break;
    // break;
    // case WM_LBUTTONDOWN: {
    //     QueueKeyEvent(KeyCode::LMouse, KeyState::Pressed, window->base);
    // }
    // break;
    // case WM_LBUTTONUP: {
    //     QueueKeyEvent(KeyCode::LMouse, KeyState::Released, window->base);
    // }
    // break;
    // case WM_RBUTTONDOWN: {
    //     QueueKeyEvent(KeyCode::RMouse, KeyState::Pressed, window->base);
    // }
    // break;
    // case WM_RBUTTONUP: {
    //     QueueKeyEvent(KeyCode::RMouse, KeyState::Released, window->base);
    // }
    // break;
    // case WM_MOUSEMOVE: {
    //     const int x = GET_X_LPARAM(lParam);
    //     const int y = GET_Y_LPARAM(lParam);
    //     QueueMouseMoveEvent(x, y, window->base);
    // }
    // break;
    default: result = DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return result;
}

Window::Window() : mImpl{nullptr} {}

Window::Window(const char* title, int width, int height)
{
    Init(title, width, height);
}

void Window::Init(const char* title, int width, int height)
{
    mImpl = new (AllocTag::Permanent) PlatformWindow;
    mImpl->cursorMode = CursorMode::Visible;
    WNDCLASSA wndClass{};
    wndClass.lpszClassName = "Basic Window Class";
    wndClass.hInstance = gWin32.hInstance;
    wndClass.lpfnWndProc = WindowProc;
    wndClass.style = CS_HREDRAW | CS_VREDRAW;

    RegisterClassA(&wndClass);

    mImpl->hwnd = CreateWindowExA(
        0, "Basic Window Class", title, WS_OVERLAPPEDWINDOW | WS_VISIBLE, 0, 0,
        width, height, nullptr, nullptr, gWin32.hInstance, mImpl);

    // Just mouse for now
    const RAWINPUTDEVICE devices[] = {
        {.usUsagePage = 0x01,
         .usUsage = 0x02,
         .dwFlags = 0,
         .hwndTarget = mImpl->hwnd}
    };

    if (!RegisterRawInputDevices(devices, 1, sizeof(devices[0])))
    {
        Platform::DebugPrintf("Failed to register raw input");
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
