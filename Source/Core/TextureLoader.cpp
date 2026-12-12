#include "Assets/AssetLib.h"
#include "Core/AssetLoader.h"
#include "Core/File.h"
#include "Core/Logger.h"
#include "Core/Memory.h"
#include "Graphics/GraphicsDevice.h"
#include "Lib/String.h"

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

static constexpr DWORD DDSCAPS2_CUBEMAP = 0x200;
static constexpr UINT DDS_RESOURCE_MISC_TEXTURECUBE = 0x4;

template <>
bool AssetLoader<Gfx::Texture>::Load(StringView path, Gfx::Texture& asset)
{

    File* file = gFileSystem.OpenFileRead(Assets::GetPath(path));
    if (!file)
    {
        LOG_ERROR("Failed to open texture file at {}", path);
        return false;
    }

    if (file->GetSize() < 128)
    {
        LOG_ERROR("DDS file {} is too small", path);
        gFileSystem.Close(file);
        return false;
    }

    alignas(4) u8 buf[sizeof(DDS_HEADER) + sizeof(DWORD)];

    file->Read(&buf, sizeof(buf));

    // TODO: Endianness?
    const DWORD magic = *reinterpret_cast<DWORD*>(buf);
    if (magic != MAKEFOURCC('D', 'D', 'S', ' '))
    {
        LOG_ERROR("Invalid DDS file at {}", path);
        gFileSystem.Close(file);
        return false;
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
        file->Read(&header10, sizeof(header10));
        hasHeader10 = true;
    }

    constexpr DWORD requiredFlags =
        DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    if ((header.dwFlags & requiredFlags) != requiredFlags)
    {
        LOG_ERROR("Missing required DDS flags");
        gFileSystem.Close(file);
        return false;
    }

    if (header.dwSize != 124)
    {
        LOG_ERROR("Invalid dwSize");
        gFileSystem.Close(file);
        return false;
    }

    if (!(header.ddspf.dwFlags & DDS_FOURCC))
    {
        LOG_ERROR("Expected texture to have DDS_FOURCC flag set");
        gFileSystem.Close(file);
        return false;
    }

    DXGI_FORMAT format;
    D3D12_RESOURCE_DIMENSION resourceDim = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    usize arrayCount = 1;
    bool isCube = false;
    if (hasHeader10)
    {
        arrayCount = header10.arraySize;
        format = header10.dxgiFormat;
        resourceDim = header10.resourceDimension;
        isCube = (header10.miscFlag & DDS_RESOURCE_MISC_TEXTURECUBE) != 0;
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
        case MAKEFOURCC('B', 'C', '5', 'U'):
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
            LOG_ERROR("Unsupported texture format {}", header.ddspf.dwFourCC);
            gFileSystem.Close(file);
            return false;
        }

        isCube = (header.dwCaps2 & DDSCAPS2_CUBEMAP) != 0;
    }

    if (isCube)
    {
        if (resourceDim != D3D12_RESOURCE_DIMENSION_TEXTURE2D)
        {
            LOG_ERROR("Cubemap must be 2D");
            gFileSystem.Close(file);
            return false;
        }
        arrayCount *= 6;
    }
    const usize mipCount = header.dwMipMapCount == 0 ? 1 : header.dwMipMapCount;

    const usize dataSize = file->GetSize() - sizeof(DDS_HEADER) -
                           sizeof(DWORD) -
                           (hasHeader10 ? sizeof(DDS_HEADER_DXT10) : 0);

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

    ArenaScope arenaScope{gMemorySystem.GetScratch()};
    auto* textureData = arenaScope.AllocateArr<u8>(dataSize);
    file->Read(textureData, dataSize);

    const Gfx::TextureDesc desc = {.resourceDesc = resourceDesc,
                                   .viewFlags = Gfx::TextureView_Srv,
                                   .cubeMap = isCube};
    const bool ret = gGraphicsDevice.CreateTexture(desc, textureData, asset);
    gFileSystem.Close(file);
    return ret;
}

template <> void AssetLoader<Gfx::Texture>::Unload(Gfx::Texture& asset)
{
    gGraphicsDevice.DestroyTexture(asset);
}
