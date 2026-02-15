#pragma once

#include <d3d12.h>
#include "Common.h"

namespace DX12
{
inline constexpr DXGI_FORMAT BackBufferFormat = DXGI_FORMAT_R8G8B8A8_UNORM;
inline constexpr DXGI_FORMAT DepthStencilFormat = DXGI_FORMAT_D24_UNORM_S8_UINT;
inline constexpr usize SampleCount = 4;
inline constexpr usize SwapchainLength = 2;
inline constexpr usize FramesInFlight = 3;
} // namespace DX12
