#include "Texture.h"
#include "DX12Renderer.h"
#include "DX12Utils.h"
#include "File.h"
#include "Memory.h"
#include "Platform.h"
#include "RenderCommon.h"
#include "String.h"
#include "Win32Common.h"

namespace DX12
{

Texture::~Texture()
{
    resource->Release();
    gRenderSystem.GetResourceHeap().FreeBindlessDescriptor(descriptorIndex);
}

struct DDS_PIXELFORMAT
{
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwFourCC;
    DWORD dwRGBBitCount;
    DWORD dwRBitMask;
    DWORD dwGBitMask;
    DWORD dwBBitMask;
    DWORD dwABitMask;
};

struct DDS_HEADER
{
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwHeight;
    DWORD dwWidth;
    DWORD dwPitchOrLinearSize;
    DWORD dwDepth;
    DWORD dwMipMapCount;
    DWORD dwReserved1[11];
    DDS_PIXELFORMAT ddspf;
    DWORD dwCaps;
    DWORD dwCaps2;
    DWORD dwCaps3;
    DWORD dwCaps4;
    DWORD dwReserved2;
};

struct DDS_HEADER_DXT10
{
    DXGI_FORMAT dxgiFormat;
    D3D12_RESOURCE_DIMENSION resourceDimension;
    UINT miscFlag;
    UINT arraySize;
    UINT miscFlags2;
};

static constexpr DWORD DDS_FOURCC = 0x00000004;
static constexpr DWORD DDS_RGB = 0x00000040;
static constexpr DWORD DDS_RGBA = 0x00000041;
static constexpr DWORD DDS_LUMINANCE = 0x00020000;
static constexpr DWORD DDS_LUMINANCEA = 0x00020001;
static constexpr DWORD DDS_ALPHAPIXELS = 0x00000001;
static constexpr DWORD DDS_ALPHA = 0x00000002;
static constexpr DWORD DDS_PAL8 = 0x00000020;
static constexpr DWORD DDS_PAL8A = 0x00000021;
static constexpr DWORD DDS_BUMPLUMINANCE = 0x00040000;
static constexpr DWORD DDS_BUMPDUDV = 0x00080000;
static constexpr DWORD DDS_BUMPDUDVA = 0x00080001;

static constexpr DWORD DDSD_CAPS = 0x1;
static constexpr DWORD DDSD_HEIGHT = 0x2;
static constexpr DWORD DDSD_WIDTH = 0x4;
static constexpr DWORD DDSD_PITCH = 0x8;
static constexpr DWORD DDSD_PIXELFORMAT = 0x1000;
static constexpr DWORD DDSD_MIPMAPCOUNT = 0x20000;
static constexpr DWORD DDSD_LINEARSIZE = 0x80000;
static constexpr DWORD DDSD_DEPTH = 0x800000;

Texture* LoadTextureFromDDS(const char* name)
{
    char path[256];
    constexpr const char* textureRoot = ASSET_ROOT "/Textures/";
    constexpr usize rootLen = StrLen(textureRoot);
    const usize nameLen = StrLen(name);
    ASSERT(rootLen + nameLen + 1 < 256);
    std::memcpy(path, textureRoot, rootLen);
    std::memcpy(path + rootLen, name, nameLen);
    path[rootLen + nameLen] = '\0';

    File file = gFileSystem.OpenFileRead(path);
    if (file.GetSize() < 128)
    {
        Platform::DebugPrintf("File is too small");
        return nullptr;
    }

    alignas(4) u8 buf[sizeof(DDS_HEADER) + sizeof(DWORD)];

    file.Read(&buf, sizeof(buf));

    // TODO: Endianness?
    const DWORD magic = *reinterpret_cast<DWORD*>(buf);
    if (magic != MAKEFOURCC('D', 'D', 'S', ' '))
    {
        Platform::DebugPrintf("Invalid DDS file at %s\n", path);
        return nullptr;
    }

    const DDS_HEADER header =
        *reinterpret_cast<DDS_HEADER*>(buf + sizeof(DWORD));

    // TODO:This should use Optional<T> when I implement that
    DDS_HEADER_DXT10 header10 = {};
    bool hasHeader10 = false;

    // TODO: Check if it could possibly be DX11 or DX12
    if (header.ddspf.dwFlags == DDS_FOURCC &&
        header.ddspf.dwFourCC == MAKEFOURCC('D', 'X', '1', '0'))
    {
        file.Read(&header10, sizeof(header10));
        hasHeader10 = true;
    }

    constexpr DWORD requiredFlags =
        DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    if ((header.dwFlags & requiredFlags) != requiredFlags)
    {
        Platform::DebugPrintf("Missing required DDS flags\n");
        return nullptr;
    }

    if (header.dwSize != 124)
    {
        Platform::DebugPrintf("Invalid dwSize\n");
        return nullptr;
    }

    if (!(header.ddspf.dwFlags & DDS_FOURCC))
    {
        Platform::DebugPrintf("Expected texture to have DDS_FOURCC flag set\n");
        return nullptr;
    }

    DXGI_FORMAT format;
    D3D12_RESOURCE_DIMENSION resourceDim = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    usize arrayCount = 1;
    if (hasHeader10)
    {
        arrayCount = header10.arraySize;
        format = header10.dxgiFormat;
        resourceDim = header10.resourceDimension;
    }
    else
    {
        switch (header.ddspf.dwFourCC)
        {
        case MAKEFOURCC('D', 'X', 'T', '1'):
            format = DXGI_FORMAT_BC1_UNORM;
            break;
        case MAKEFOURCC('D', 'X', 'T', '3'):
            format = DXGI_FORMAT_BC2_UNORM;
            break;
        case MAKEFOURCC('D', 'X', 'T', '5'):
            format = DXGI_FORMAT_BC3_UNORM;
            break;
        case MAKEFOURCC('B', 'C', '4', 'U'):
            format = DXGI_FORMAT_BC4_UNORM;
            break;
        case MAKEFOURCC('B', 'C', '4', 'S'):
            format = DXGI_FORMAT_BC4_SNORM;
            break;
        case MAKEFOURCC('A', 'T', 'I', '2'):
            format = DXGI_FORMAT_BC5_UNORM;
            break;
        case MAKEFOURCC('B', 'C', '5', 'S'):
            format = DXGI_FORMAT_BC5_SNORM;
            break;
        case MAKEFOURCC('R', 'G', 'B', 'G'):
            format = DXGI_FORMAT_R8G8_B8G8_UNORM;
            break;
        case MAKEFOURCC('G', 'R', 'G', 'B'):
            format = DXGI_FORMAT_G8R8_G8B8_UNORM;
            break;
        case 36: format = DXGI_FORMAT_R16G16B16A16_UNORM; break;
        case 110: format = DXGI_FORMAT_R16G16B16A16_SNORM; break;
        case 111: format = DXGI_FORMAT_R16_FLOAT; break;
        case 112: format = DXGI_FORMAT_R16G16_FLOAT; break;
        case 113: format = DXGI_FORMAT_R16G16B16A16_FLOAT; break;
        case 114: format = DXGI_FORMAT_R32_FLOAT; break;
        case 115: format = DXGI_FORMAT_R32G32_FLOAT; break;
        case 116: format = DXGI_FORMAT_R32G32B32A32_FLOAT; break;
        default:
            Platform::DebugPrintf("Unsupported texture format %d\n",
                                  header.ddspf.dwFourCC);
            return nullptr;
        }
    }
    const usize mipCount = header.dwMipMapCount == 0 ? 1 : header.dwMipMapCount;

    const usize dataSize = file.GetSize() - sizeof(DDS_HEADER) - sizeof(DWORD) -
                           (hasHeader10 ? sizeof(DDS_HEADER_DXT10) : 0);

    const usize numResources = arrayCount * mipCount;

    const D3D12_RESOURCE_DESC resourceDesc = {
        .Dimension = resourceDim,
        .Alignment = 0,
        .Width = header.dwWidth,
        .Height = header.dwHeight,
        .DepthOrArraySize = (resourceDim == D3D12_RESOURCE_DIMENSION_TEXTURE3D)
                                ? static_cast<UINT16>(header.dwDepth)
                                : static_cast<UINT16>(arrayCount),
        .MipLevels = static_cast<UINT16>(mipCount),
        .Format = format,
        .SampleDesc = {.Count = 1, .Quality = 0},
        .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
        .Flags = D3D12_RESOURCE_FLAG_NONE};

    const D3D12_HEAP_PROPERTIES heapProps =
        DX12::Utils::HeapProperties(D3D12_HEAP_TYPE_DEFAULT);

    ID3D12Resource* resource;
    HR_CHECK(Renderer::Get().GetDevice()->CreateCommittedResource(
        &heapProps, D3D12_HEAP_FLAG_NONE, &resourceDesc,
        D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&resource)));

    ArenaScope arenaScope{gScratchAllocator};
    auto* footprints =
        arenaScope.AllocateArr<D3D12_PLACED_SUBRESOURCE_FOOTPRINT>(
            numResources);
    auto* rowSizes = arenaScope.AllocateArr<UINT64>(numResources);
    auto* numRows = arenaScope.AllocateArr<UINT>(numResources);

    UINT64 totalBytes;
    Renderer::Get().GetDevice()->GetCopyableFootprints(
        &resourceDesc, 0, static_cast<UINT>(numResources), 0, nullptr, nullptr,
        nullptr, &totalBytes);

    auto* textureData = arenaScope.AllocateArr<u8>(dataSize);
    file.Read(textureData, dataSize);

    UploadBuffer& upload = Renderer::Get().GetUploadBuffer();
    const UploadContext uploadCtx = upload.ResourceUploadBegin(
        totalBytes, D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT);

    Renderer::Get().GetDevice()->GetCopyableFootprints(
        &resourceDesc, 0, static_cast<UINT>(numResources),
        uploadCtx.bufferOffset, footprints, numRows, rowSizes, nullptr);

    for (usize i = 0; i < numResources; i++)
    {
        u8* dst =
            uploadCtx.mapped + (footprints[i].Offset - uploadCtx.bufferOffset);
        for (usize row = 0; row < numRows[i]; row++)
        {
            std::memcpy(dst + row * footprints[i].Footprint.RowPitch,
                        textureData, rowSizes[i]);
            textureData += rowSizes[i];
        }
        const D3D12_TEXTURE_COPY_LOCATION dstRegion = {
            .pResource = resource,
            .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX,
            .SubresourceIndex = static_cast<UINT>(i)};

        const D3D12_TEXTURE_COPY_LOCATION srcRegion = {
            .pResource = uploadCtx.buffer,
            .Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT,
            .PlacedFootprint = footprints[i]};

        uploadCtx.cmdList->CopyTextureRegion(&dstRegion, 0, 0, 0, &srcRegion,
                                             nullptr);
    }
    upload.ResourceUploadSubmit(uploadCtx);

    Texture* tex = new Texture{
        .resource = resource,
        .dimension = resourceDim,
        .format = format,
        .mipCount = mipCount,
        .arrayCount = arrayCount,
        .width = header.dwWidth,
        .height = header.dwHeight,
        .depth = header.dwDepth,
        .descriptorIndex =
            Renderer::Get().GetResourceHeap().AllocateBindlessDescriptor()};

    // TODO: Don't hardcode view dimension
    const D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {
        .Format = tex->format,
        .ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D,
        .Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING,
        .Texture2D = {.MostDetailedMip = 0,
                      .MipLevels = static_cast<UINT>(mipCount),
                      .PlaneSlice = 0,
                      .ResourceMinLODClamp = 0.0f}};

    Renderer::Get().GetDevice()->CreateShaderResourceView(
        resource, &srvDesc,
        Renderer::Get().GetResourceHeap().GetCpuHandleForIndex(
            tex->descriptorIndex));

    return tex;
} // namespace DX12
} // namespace DX12
