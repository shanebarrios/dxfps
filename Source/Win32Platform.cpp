#include "Platform.h"

#include "Win32Common.h"

namespace Platform
{
void PollEvents()
{
    MSG msg;
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}
} // namespace Platform
