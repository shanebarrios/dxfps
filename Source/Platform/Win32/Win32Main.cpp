#include "Platform/Win32/Win32Common.h"

int RealMain();

int WINAPI wWinMain(HINSTANCE hInstance,
                    [[maybe_unused]] HINSTANCE hPrevInstance,
                    [[maybe_unused]] LPWSTR lpCmdLine,
                    [[maybe_unused]] int nShowCmd)
{
    gWin32.hInstance = hInstance;

    return RealMain();
}
