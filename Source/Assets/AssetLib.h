#pragma once

#include "Graphics/RenderCommon.h"
#include "Lib/EnumMap.h"
#include "Lib/String.h"
#include "Lib/Types.h"

// .mesh file format
// [MeshFileHeader] [submeshCount * submeshes] [position blob] [normal blob]
// [tangent blob] [uv blob] [index blob]

// .prefab file format
// [PrefabFileHeader] [nodeCount * matrices] [nodeCount * parent
// indices] [nodeCount * string table offset] [nodeCount *
// mesh file hash] [string table]

namespace Assets
{
static constexpr const StringView RawPath = "../Assets";
static constexpr const StringView ExportPath = "../AssetsExport";

inline String GetRawPath(StringView path)
{
    return String{RawPath}.AppendPath(path);
}

inline String GetPath(StringView path)
{
    return String{ExportPath}.AppendPath(path);
}

struct SubmeshRecord
{
    StringID materialPath;
    u32 indexBegin;
    u32 indexCount;
    Float3 boundMin;
    Float3 boundMax;
};

struct MeshHeader
{
    u32 magic;
    u32 version;
    u32 vertexCount;
    u32 indexCount;
    u32 submeshCount;
    DXGI_FORMAT positionFormat;
    DXGI_FORMAT normalFormat;
    DXGI_FORMAT tangentFormat;
    DXGI_FORMAT uvFormat;
    DXGI_FORMAT indexFormat;
};

struct PrefabHeader
{
    u32 magic;
    u32 version;
    u32 nodeCount;
    u32 stringTableSize;
};

enum class TextureSlot
{
    BaseColor,
    MetallicRoughness,
    Normal,
    Occlusion,
    Emissive,
    Count
};

struct MatHeader
{
    u32 magic;
    u32 version;
    EnumMap<TextureSlot, StringID> textures;
    Float4 baseColorFactor;
    float metallicFactor;
    float roughnessFactor;
    float occlusionStrength;
    float normalScale;
    Float3 emissiveFactor;
    float alphaCutoff;
    ShaderType shaderType;
    BlendMode blendMode;
    u32 flags;
    u32 nameLen;
};

inline constexpr u32 MeshMagic = 'MESH';
inline constexpr u32 PrefabMagic = 'PFAB';
inline constexpr u32 MaterialMagic = 'MATL';
inline constexpr u32 MeshVersion = 1;
inline constexpr u32 PrefabVersion = 1;
inline constexpr u32 MaterialVersion = 1;

} // namespace Assets
