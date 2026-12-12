#pragma once

struct PlatformWindow;

enum class CursorMode
{
    Visible,
    Hidden
};

enum class DisplayMode
{
    BorderlessFullscreen,
    Windowed
};

class Window
{
  public:
    // Width and height of 0 makes the dimensions automatic to fit display
    void Init(const char* title, int width, int height,
              DisplayMode displayMode);

    void Shutdown();

    void* GetNativeHandle() const;

    int GetClientWidth() const;

    int GetClientHeight() const;

    bool ShouldClose() const;

    void SetCaption(const char* str);

    void SetCursorMode(CursorMode mode);

  private:
    PlatformWindow* mImpl;
};

inline Window gMainWindow;
