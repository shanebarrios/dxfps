#include "Core/AssetLoader.h"

#include "Assets/AssetLib.h"
#include "Core/AssetManager.h"
#include "Core/File.h"
#include "Graphics/DX12Utils.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/Mesh.h"

template <> bool AssetLoader<Gfx::Mesh>::Load(StringView path, Gfx::Mesh& asset)
{
    File* file = gFileSystem.OpenFileRead(Assets::GetPath(path));
    if (!file)
        return false;

    Assets::MeshHeader header;
    file->Read(&header, sizeof(header));
    ASSERT(header.magic == Assets::MeshMagic &&
           header.version == Assets::MeshVersion);
    ASSERT(header.positionFormat == Gfx::VertexPos32::Format &&
           header.normalFormat == Gfx::VertexNorm32::Format &&
           header.tangentFormat == Gfx::VertexTan32::Format &&
           header.uvFormat == Gfx::VertexUV32::Format &&
           header.indexFormat == DXGI_FORMAT_R32_UINT);

    ArenaScope arena = gMemorySystem.GetScratch();
    auto* submeshRecords =
        arena.AllocateArr<Assets::SubmeshRecord>(header.submeshCount);
    file->Read(submeshRecords,
               header.submeshCount * sizeof(Assets::SubmeshRecord));
    asset.submeshes.Reserve(header.submeshCount);
    for (u32 i = 0; i < header.submeshCount; i++)
    {
        const auto& record = submeshRecords[i];
        asset.submeshes.Append(Gfx::Submesh{
            .indexBegin = record.indexBegin,
            .indexCount = record.indexCount,
            .material = gAssetManager.LoadOrGet<Material>(record.materialPath),
            .aabb = {Math::Point3{record.boundMin},
                     Math::Point3{record.boundMax}}});
    }

    const usize posSize = header.vertexCount * sizeof(Gfx::VertexPos32);
    const usize normSize = header.vertexCount * sizeof(Gfx::VertexNorm32);
    const usize tanSize = header.vertexCount * sizeof(Gfx::VertexTan32);
    const usize uvSize = header.vertexCount * sizeof(Gfx::VertexUV32);
    const usize indexSize = header.indexCount * sizeof(u32);
    const usize totalSize = posSize + normSize + tanSize + uvSize + indexSize;

    asset.suballocation = gRenderer.SuballocateMesh(totalSize);

    Gfx::UploadBuffer& uploadBuf = gGraphicsDevice.GetUploadBuffer();
    Gfx::UploadContext uploadCtx = uploadBuf.ResourceUploadBegin(totalSize, 4);

    Graphics::GPUBuffer& megabuffer = gRenderer.GetMegaMeshBuffer();

    usize relOffset = 0;
    usize fileOffset = 0;

    auto readAndCreateView = [&](usize size, Gfx::BufferView& outView,
                                 DXGI_FORMAT format) {
        const usize elementSize = DX12::Utils::GetSizeForFormat(format);
        const usize base = asset.suballocation.offset;
        const usize globalOffset =
            (base + relOffset + elementSize - 1) / elementSize * elementSize;
        relOffset = globalOffset - base;
        file->Read(uploadCtx.mapped + relOffset, size);
        outView = {
            gGraphicsDevice.CreateSRV(megabuffer, globalOffset, size, format),
            globalOffset, size};
        relOffset += size;
        fileOffset += size;
    };

    readAndCreateView(posSize, asset.posView, Gfx::VertexPos32::Format);
    readAndCreateView(normSize, asset.normalView, Gfx::VertexNorm32::Format);
    readAndCreateView(tanSize, asset.tangentView, Gfx::VertexTan32::Format);
    readAndCreateView(uvSize, asset.uvView, Gfx::VertexUV32::Format);

    file->Read(uploadCtx.mapped + fileOffset, indexSize);
    asset.indexView = {.descriptor = {},
                       .offset = fileOffset + asset.suballocation.offset,
                       .size = indexSize};

    uploadCtx.cmdList->CopyBufferRegion(
        megabuffer.resource, asset.suballocation.offset, uploadCtx.buffer,
        uploadCtx.bufferOffset, totalSize);

    uploadBuf.ResourceUploadSubmit(uploadCtx);
    gFileSystem.Close(file);

    return true;
}

template <> void AssetLoader<Gfx::Mesh>::Unload(Gfx::Mesh& asset)
{
    gRenderer.FreeMeshSuballocation(asset.suballocation);
    for (Gfx::Submesh& submesh : asset.submeshes)
    {
        gAssetManager.Release(submesh.material);
    }
    // TODO: Free the SRVs
}
