#pragma once

#include "Graphics/RenderCommon.h"

namespace Graphics
{

MeshBuffers UploadMeshData(const void* vetices, usize vertexCount,
                           usize vertexStride, Span<const u16> indices);

template <typename VertexT>
inline MeshBuffers UploadMeshData(Span<const VertexT> vertices,
                                  Span<const u16> indices)
{
    return UploadMeshData(vertices.Data(), vertices.Size(), sizeof(VertexT),
                          indices);
}

template <typename VertexT>
inline MeshBuffers UploadMeshData(const DynArray<VertexT>& vertices,
                                  const DynArray<u16>& indices)
{
    return UploadMeshData(Span<const VertexT>{vertices},
                          Span<const u16>{indices});
}

} // namespace Graphics
