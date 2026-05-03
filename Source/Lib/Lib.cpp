#include "Lib.h"

#include "Core/File.h"
#include "Core/Logger.h"

namespace SbLib
{
void Init()
{
    Platform::Init();
    gLogger.Init();
    gFileSystem.Init();
}

void Shutdown()
{
    gFileSystem.Shutdown();
    gLogger.Shutdown();
    Platform::Shutdown();
}
} // namespace SbLib
