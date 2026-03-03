#pragma once

#include "Common.h"
#include "Memory.h"
#include <d3d12.h>

namespace DX12
{
inline constexpr DXGI_FORMAT BackBufferFormat = DXGI_FORMAT_R8G8B8A8_UNORM;
inline constexpr DXGI_FORMAT DepthStencilFormat = DXGI_FORMAT_D24_UNORM_S8_UINT;
inline constexpr usize SampleCount = 4;
inline constexpr usize SwapchainLength = 2;
inline constexpr usize FramesInFlight = 3;
inline constexpr usize StaticVertexSize = 4_MB;
inline constexpr usize StaticIndexSize = 1_MB;
inline constexpr usize TempBufferSize = 1_MB;
inline constexpr usize UploadBufferSize = 512_MB;
inline constexpr usize StaticConstantBufferSize = 1_MB;
inline constexpr u32 ResourceDescriptorHeapSize = 512;

} // namespace DX12
