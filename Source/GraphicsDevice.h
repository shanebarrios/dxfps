#pragma once

#include "DX12Common.h"
#include "Array.h"

namespace DX12
{
class GraphicsDevice
{
  public:
    ID3D12Device* device;
    ID3D12CommandQueue* graphicsQueue;
    Array<ID3D12Resource*, SwapchainLength> SwapchainBuffers;
    ID3D12Resource* depthStencilBuffer;
};
} // namespace DX12
