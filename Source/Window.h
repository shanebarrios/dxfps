#pragma once
#include <memory>
#include <functional>
#include <string_view>

struct PlatformWindow;

class Window;
using ActivateCallback = std::function<void(bool)>;
using ResizeCallback = std::function<void(int, int)>;

class Window
{
  public:
    Window(std::string_view title, int width, int height);

    ~Window();

    void* GetNativeHandle() const;

    int GetClientWidth() const;

    int GetClientHeight() const;

    bool ShouldClose() const;

    void SetCaption(std::string_view str);

    void SetActivateCallback(ActivateCallback fun);

    void SetResizeCallback(ResizeCallback callback);

  private:
    std::unique_ptr<PlatformWindow> m_impl{};
};
