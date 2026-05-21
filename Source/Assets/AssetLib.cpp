#include "AssetLib.h"
#include "Core/File.h"

namespace Assets
{
struct MeshFileHeader
{
    u32 magic;
    u32 version;
    u32 vertexSize;
    u32 indexSize;
    u32 submeshCount;
    VertexFormat vertexFormat;
    u8 perIndexSize;
};

struct PrefabFileHeader
{
    u32 magic;
    u32 version;
    u32 nodeCount;
    u32 firstNode;
    u32 stringTableCount;
};

} // namespace Assets
