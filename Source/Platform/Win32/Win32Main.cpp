#include "Core/Engine.h"
#include "Platform/Win32/Win32Common.h"

int WINAPI wWinMain(HINSTANCE hInstance,
                    [[maybe_unused]] HINSTANCE hPrevInstance,
                    [[maybe_unused]] LPWSTR lpCmdLine,
                    [[maybe_unused]] int nShowCmd)
{
    gWin32.hInstance = hInstance;

    Engine::Init();
    Engine::MainLoop();
    Engine::Shutdown();

    return 0;
}
