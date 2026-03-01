#pragma once

#include "Common.h"
#include "DX12Common.h"

namespace DX12
{
class UploadBuffer;
using DescriptorIndex = u32;

struct Texture
{
    ID3D12Resource* resource;
    D3D12_RESOURCE_DIMENSION dimension;
    DXGI_FORMAT format;
    usize mipCount;
    usize arrayCount;
    usize width;
    usize height;
    usize depth;
    DescriptorIndex descriptorIndex;

    ~Texture();
};

Texture* LoadTextureFromDDS(const char* name);

} // namespace DX12
