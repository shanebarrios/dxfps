#pragma once

struct PlatformWindow;

enum class CursorMode
{
    Visible,
    Hidden
};

class Window
{
  public:
    void Init(const char* title, int width, int height);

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
