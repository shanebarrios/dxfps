
#include "App.h"
#include "Win32Common.h"
#include <combaseapi.h>

HINSTANCE g_hInstance;

static void GlobalInit()
{
    HR_CHECK(CoInitializeEx(nullptr, COINITBASE_MULTITHREADED));
}

static void GlobalShutdown()
{
    CoUninitialize();
}

int WINAPI wWinMain(HINSTANCE _hInstance, HINSTANCE hPrevInstance,
                    LPWSTR lpCmdLine, int nShowCmd)
{
    g_hInstance = _hInstance;

    GlobalInit();

    {
        App app{"DirectX"};
        app.Run();
    }

    GlobalShutdown();

    return 0;
}
