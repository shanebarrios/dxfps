#include "Graphics/GraphicsHelpers.h"
#include "Graphics/GraphicsDevice.h"

namespace Graphics
{
MeshBuffers UploadMeshData(const void* vertices, usize vertexCount,
                           usize vertexStride, Span<const u32> indices)
{
    const usize vertexSize = vertexCount * vertexStride;
    const usize indexSize = indices.Size() * sizeof(indices[0]);

    GPUBuffer* vertexBuffer =
        gGraphicsDevice.CreateBuffer({.size = vertexSize,
                                      .stride = vertexStride,
                                      .viewFlags = BufferView_Srv,
                                      .access = BufferAccess::GPULocal});
    GPUBuffer* indexBuffer =
        gGraphicsDevice.CreateBuffer({.size = indexSize,
                                      .stride = sizeof(indices[0]),
                                      .viewFlags = BufferView_None,
                                      .access = BufferAccess::GPULocal});

    const UploadContext ctx =
        gGraphicsDevice.GetUploadBuffer().ResourceUploadBegin(
            vertexSize + indexSize, 0);
    memcpy(ctx.mapped, vertices, vertexSize);
    memcpy(ctx.mapped + vertexSize, indices.Data(), indexSize);
    ctx.cmdList->CopyBufferRegion(vertexBuffer->resource, 0, ctx.buffer,
                                  ctx.bufferOffset, vertexSize);
    ctx.cmdList->CopyBufferRegion(indexBuffer->resource, 0, ctx.buffer,
                                  ctx.bufferOffset + vertexSize, indexSize);
    gGraphicsDevice.GetUploadBuffer().ResourceUploadSubmit(ctx);

    return {vertexBuffer, indexBuffer};
}
} // namespace Graphics
