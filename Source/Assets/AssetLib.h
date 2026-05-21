#pragma once

#include "Graphics/RenderCommon.h"
#include "Lib/String.h"
#include "Lib/Types.h"

// .mesh file format
// [MeshFileHeader] [submeshCount * submeshes] [vertex blob] [index blob]

// .prefab file format
// [PrefabFileHeader] [nodeCount * matrices] [nodeCount * parent
// indices] [nodeCount * string table offset] [nodeCount *
// mesh file hash] [string table]

namespace Assets
{
static constexpr const StringView RawPath = "../Assets";
static constexpr const StringView ExportPath = "../AssetsExport";

inline String Path(StringView path)
{
    return String{ExportPath}.AppendPath(path);
}

struct VertexPosNormUV32F
{
    Float3 position;
    Float3 normal;
    Float2 uv;
};

enum class VertexFormat : u8
{
    Unknown = 0,
    PosNormUV32F
};

struct SubmeshRecord
{
    StringID materialPath;
    u32 indexBegin;
    u32 indexCount;
};

struct MeshHeader
{
    u32 magic;
    u32 version;
    u32 vertexBufferSize;
    u32 indexBufferSize;
    u32 submeshCount;
    VertexFormat vertexFormat;
    u8 indexSize;
    u16 pad;
};

struct PrefabHeader
{
    u32 magic;
    u32 version;
    u32 nodeCount;
    u32 stringTableSize;
};

inline constexpr u32 MeshMagic = 'MESH';
inline constexpr u32 PrefabMagic = 'PFAB';
inline constexpr u32 MeshVersion = 1;
inline constexpr u32 PrefabVersion = 1;

} // namespace Assets
