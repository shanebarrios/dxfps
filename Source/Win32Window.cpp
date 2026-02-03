#include "Window.h"

#include "Win32Common.h"

extern HINSTANCE g_hInstance;

struct PlatformWindow
{
    HWND hwnd;
    int clientWidth;
    int clientHeight;
    struct
    {
        ActivateCallback activate;
        ResizeCallback resize;
    } callbacks;
    bool shouldClose;
};

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = 0;
    PlatformWindow* window = reinterpret_cast<PlatformWindow*>(
        GetWindowLongPtrA(hwnd, GWLP_USERDATA));
    switch (uMsg)
    {
    case WM_CREATE: {
        if (LOWORD(lParam) == WA_INACTIVE)
        {
            if (window->callbacks.activate)
                window->callbacks.activate(false);
        }
        else
        {
            LPCREATESTRUCT createStruct =
                reinterpret_cast<LPCREATESTRUCT>(lParam);
            window =
                reinterpret_cast<PlatformWindow*>(createStruct->lpCreateParams);
            SetWindowLongPtrA(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(window));
            if (window->callbacks.activate)
                window->callbacks.activate(true);
        }
    }
    break;
    case WM_CLOSE: {
        window->shouldClose = true;
    }
    break;
    case WM_DESTROY: {
        window->shouldClose = true;
        PostQuitMessage(0);
    }
    break;
    case WM_SIZE: {
        const UINT width = LOWORD(lParam);
        const UINT height = HIWORD(lParam);
        window->clientWidth = width;
        window->clientHeight = height;
        if (window->callbacks.resize)
            window->callbacks.resize(width, height);
    }
    break;
    default: result = DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return result;
}

Window::Window(std::string_view title, int width, int height)
    : m_impl{std::make_unique<PlatformWindow>()}
{
    WNDCLASSA wndClass{};
    wndClass.lpszClassName = "Basic Window Class";
    wndClass.hInstance = g_hInstance;
    wndClass.lpfnWndProc = WindowProc;
    wndClass.style = CS_HREDRAW | CS_VREDRAW;

    RegisterClassA(&wndClass);

    m_impl->hwnd = CreateWindowExA(0, "Basic Window Class", title.data(),
                                   WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                                   CW_USEDEFAULT, CW_USEDEFAULT, width, height,
                                   nullptr, nullptr, g_hInstance, m_impl.get());

    RECT rect;
    GetClientRect(m_impl->hwnd, &rect);

    m_impl->clientWidth = rect.right - rect.left;
    m_impl->clientHeight = rect.bottom - rect.top;
}

Window::~Window()
{
    if (m_impl->hwnd)
        DestroyWindow(m_impl->hwnd);
}

int Window::GetClientWidth() const
{
    return m_impl->clientWidth;
}

int Window::GetClientHeight() const
{
    return m_impl->clientHeight;
}

bool Window::ShouldClose() const
{
    return m_impl->shouldClose;
}

void* Window::GetNativeHandle() const
{
    return m_impl->hwnd;
}

void Window::SetCaption(std::string_view str)
{
    SetWindowTextA(m_impl->hwnd, str.data());
}

void Window::SetActivateCallback(ActivateCallback fun)
{
    m_impl->callbacks.activate = std::move(fun);
}

void Window::SetResizeCallback(ResizeCallback fun)
{
    m_impl->callbacks.resize = std::move(fun);
}
