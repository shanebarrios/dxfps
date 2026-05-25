// #include "Graphics/GeometryBuilder.h"
// #include "Lib/HashTable.h"
// #include "Lib/Math.h"
//
// namespace GeometryBuilder
// {
// CPUGeometry BuildCube()
// {
//     static constexpr Vertex staticVertices[] = {
//         // Front face (-Z)
//         {{-0.5f, -0.5f, -0.5f}, 0.0f, {0.0f, 0.0f, -1.0f}, 1.0f},
//         {{-0.5f, 0.5f, -0.5f}, 0.0f, {0.0f, 0.0f, -1.0f}, 0.0f},
//         {{0.5f, 0.5f, -0.5f}, 1.0f, {0.0f, 0.0f, -1.0f}, 0.0f},
//         {{0.5f, -0.5f, -0.5f}, 1.0f, {0.0f, 0.0f, -1.0f}, 1.0f},
//         // Back face (+Z)
//         {{0.5f, -0.5f, 0.5f}, 0.0f, {0.0f, 0.0f, 1.0f}, 1.0f},
//         {{0.5f, 0.5f, 0.5f}, 0.0f, {0.0f, 0.0f, 1.0f}, 0.0f},
//         {{-0.5f, 0.5f, 0.5f}, 1.0f, {0.0f, 0.0f, 1.0f}, 0.0f},
//         {{-0.5f, -0.5f, 0.5f}, 1.0f, {0.0f, 0.0f, 1.0f}, 1.0f},
//         // Left face (-X)
//         {{-0.5f, -0.5f, 0.5f}, 0.0f, {-1.0f, 0.0f, 0.0f}, 1.0f},
//         {{-0.5f, 0.5f, 0.5f}, 0.0f, {-1.0f, 0.0f, 0.0f}, 0.0f},
//         {{-0.5f, 0.5f, -0.5f}, 1.0f, {-1.0f, 0.0f, 0.0f}, 0.0f},
//         {{-0.5f, -0.5f, -0.5f}, 1.0f, {-1.0f, 0.0f, 0.0f}, 1.0f},
//         // Right face (+X)
//         {{0.5f, -0.5f, -0.5f}, 0.0f, {1.0f, 0.0f, 0.0f}, 1.0f},
//         {{0.5f, 0.5f, -0.5f}, 0.0f, {1.0f, 0.0f, 0.0f}, 0.0f},
//         {{0.5f, 0.5f, 0.5f}, 1.0f, {1.0f, 0.0f, 0.0f}, 0.0f},
//         {{0.5f, -0.5f, 0.5f}, 1.0f, {1.0f, 0.0f, 0.0f}, 1.0f},
//         // Top face (+Y)
//         {{-0.5f, 0.5f, -0.5f}, 0.0f, {0.0f, 1.0f, 0.0f}, 1.0f},
//         {{-0.5f, 0.5f, 0.5f}, 0.0f, {0.0f, 1.0f, 0.0f}, 0.0f},
//         {{0.5f, 0.5f, 0.5f}, 1.0f, {0.0f, 1.0f, 0.0f}, 0.0f},
//         {{0.5f, 0.5f, -0.5f}, 1.0f, {0.0f, 1.0f, 0.0f}, 1.0f},
//         // Bottom face (-Y)
//         {{-0.5f, -0.5f, 0.5f}, 0.0f, {0.0f, -1.0f, 0.0f}, 1.0f},
//         {{-0.5f, -0.5f, -0.5f}, 0.0f, {0.0f, -1.0f, 0.0f}, 0.0f},
//         {{0.5f, -0.5f, -0.5f}, 1.0f, {0.0f, -1.0f, 0.0f}, 0.0f},
//         {{0.5f, -0.5f, 0.5f}, 1.0f, {0.0f, -1.0f, 0.0f}, 1.0f}};
//
//     static constexpr u16 staticIndices[] = {// Front face
//                                             0, 1, 2, 0, 2, 3,
//                                             // Back face
//                                             4, 5, 6, 4, 6, 7,
//                                             // Left face
//                                             8, 9, 10, 8, 10, 11,
//                                             // Right face
//                                             12, 13, 14, 12, 14, 15,
//                                             // Top face
//                                             16, 17, 18, 16, 18, 19,
//                                             // Bottom face
//                                             20, 21, 22, 20, 22, 23};
//
//     DynArray<Vertex> vertices(sizeof(staticVertices) / sizeof(Vertex));
//     DynArray<u16> indices(sizeof(staticIndices) / sizeof(u16));
//
//     memcpy(vertices.Data(), staticVertices, sizeof(staticVertices));
//     memcpy(indices.Data(), staticIndices, sizeof(staticIndices));
//
//     return {Move(vertices), Move(indices)};
// }
//
// CPUGeometry BuildTriangle()
// {
//     static constexpr Vertex staticVertices[] = {
//         {{-0.5f, -0.5f, 0.0f}, 0.0f, {}, 0.0f},
//         {{0.0f, 0.5f, 0.0f}, 0.0f, {}, 0.0f},
//         {{0.5f, -0.5f, 0.0f}, 0.0f, {}, 0.0f}};
//
//     static constexpr u16 staticIndices[] = {0, 1, 2};
//
//     DynArray<Vertex> vertices(3);
//     DynArray<u16> indices(3);
//     memcpy(vertices.Data(), staticVertices, sizeof(staticVertices));
//     memcpy(indices.Data(), staticIndices, sizeof(staticIndices));
//     return {Move(vertices), Move(indices)};
// }
//
// CPUGeometry BuildCylinder(float r1, float r2, float h, int stacks, int
// slices)
// {
//     ASSERT(stacks > 0 && slices > 0 && r1 > 0.0f && r2 > 0.0f && h > 0.0f);
//
//     const float dh = h / stacks;
//     const float dr = (r2 - r1) / static_cast<float>(stacks);
//
//     const int ringCount = stacks + 1;
//     const int verticesPerRing = slices + 1;
//
//     DynArray<Vertex> vertices{};
//     DynArray<u16> indices{};
//
//     vertices.Reserve((ringCount + 2) * (slices + 1) + 2);
//     indices.Reserve(6 * slices * (stacks + 1));
//
//     // Side vertices
//     for (int ringIndex = 0; ringIndex < ringCount; ringIndex++)
//     {
//         const float ringRadius = r1 + dr * ringIndex;
//         const float ringHeight = -h / 2.0f + dh * ringIndex;
//
//         for (int sliceIndex = 0; sliceIndex <= slices; sliceIndex++)
//         {
//             const float theta =
//                 (static_cast<float>(sliceIndex) / static_cast<float>(slices))
//                 * Math::Pi2;
//             const Float3 pos = {.x = ringRadius * Math::Cos(theta),
//                                 .y = ringHeight,
//                                 .z = ringRadius * Math::Sin(theta)};
//             const Float3 normal = {
//                 .x = Math::Cos(theta), .y = 0.0f, .z = Math::Sin(theta)};
//             vertices.AppendInPlace(pos, 0.0f, normal, 0.0f);
//         }
//     }
//
//     // Side indices
//     for (u16 i = 0; i < stacks; i++)
//     {
//         const u16 curRingBeginIndex = static_cast<u16>(i * verticesPerRing);
//         const u16 upRingBeginIndex =
//             static_cast<u16>(curRingBeginIndex + verticesPerRing);
//         for (u16 j = 0; j < slices; j++)
//         {
//             indices.Append(curRingBeginIndex + j);
//             indices.Append(upRingBeginIndex + j);
//             indices.Append(upRingBeginIndex + j + 1);
//             indices.Append(curRingBeginIndex + j);
//             indices.Append(upRingBeginIndex + j + 1);
//             indices.Append(curRingBeginIndex + j + 1);
//         }
//     }
//
//     auto buildBase = [slices, &vertices, &indices, r1, r2, h]<bool bottom>()
//     {
//         float y;
//         float radius;
//         Float3 normal;
//         if constexpr (bottom)
//         {
//             y = -h / 2.0f;
//             radius = r1;
//             normal = Float3{0.0f, -1.0f, 0.0f};
//         }
//         else
//         {
//             y = h / 2.0f;
//             radius = r2;
//             normal = Float3{0.0f, 1.0f, 0.0f};
//         }
//         const u16 middleVertexIndex = static_cast<u16>(vertices.Size());
//         vertices.AppendInPlace(Float3{.x = 0.0f, .y = y, .z = 0.0f}, 0.0f,
//                                normal, 0.0f);
//         for (int sliceIndex = 0; sliceIndex <= slices; sliceIndex++)
//         {
//             const float theta =
//                 (static_cast<float>(sliceIndex) / static_cast<float>(slices))
//                 * Math::Pi2;
//             const Float3 pos = {.x = radius * Math::Cos(theta),
//                                 .y = y,
//                                 .z = radius * Math::Sin(theta)};
//             vertices.AppendInPlace(pos, 0.0f, normal, 0.0f);
//         }
//
//         for (u16 sliceIndex = 0; sliceIndex < slices; sliceIndex++)
//         {
//             // Making sure we wind clockwise
//             indices.Append(middleVertexIndex);
//             if constexpr (bottom)
//             {
//                 indices.Append(middleVertexIndex + sliceIndex + 1);
//                 indices.Append(middleVertexIndex + sliceIndex + 2);
//             }
//             else
//             {
//                 indices.Append(middleVertexIndex + sliceIndex + 2);
//                 indices.Append(middleVertexIndex + sliceIndex + 1);
//             }
//         }
//     };
//
//     buildBase.template operator()<true>();
//     buildBase.template operator()<false>();
//
//     return {Move(vertices), Move(indices)};
// }
//
// CPUGeometry BuildGeosphere(int subdivisions)
// {
//     ASSERT(subdivisions > 0);
//     subdivisions = Math::Min(subdivisions, 6);
//     constexpr float x1 = 0.525731f;
//     constexpr float x2 = 0.850651f;
//
//     static constexpr Float3 staticPositions[] = {
//         Float3{-x1, 0.0f, x2}, Float3{x1, 0.0f, x2},   Float3{-x1, 0.0f,
//         -x2}, Float3{x1, 0.0f, -x2}, Float3{0.0f, x2, x1},   Float3{0.0f, x2,
//         -x1}, Float3{0.0f, -x2, x1}, Float3{0.0f, -x2, -x1}, Float3{x2, x1,
//         0.0f}, Float3{-x2, x1, 0.0f}, Float3{x2, -x1, 0.0f},  Float3{-x2,
//         -x1, 0.0f}};
//
//     static constexpr u16 staticIndices[] = {
//         1, 4,  0, 4, 9, 0,  4, 5, 9,  8, 5, 4,  1,  8,  4, 1, 10, 8,  10, 3,
//         8, 8,  3, 5, 3, 2,  5, 3, 7,  2, 3, 10, 7,  10, 6, 7, 6,  11, 7,  6,
//         0, 11, 6, 1, 0, 10, 1, 6, 11, 0, 9, 2,  11, 9,  5, 2, 9,  11, 2,  7};
//
//     DynArray<Vertex> vertices(sizeof(staticPositions) / sizeof(Float3));
//     DynArray<u16> indices(sizeof(staticIndices) / sizeof(u16));
//
//     memcpy(indices.Data(), staticIndices, sizeof(staticIndices));
//     for (usize i = 0; i < vertices.Size(); i++)
//     {
//         Vertex& vertex = vertices[i];
//         vertex.pos = staticPositions[i];
//     }
//
//     HashTable<u64, u16> midpointCache{};
//
//     u16 largest = 0;
//
//     auto getMidpoint = [&vertices, &midpointCache, &largest](
//                            u16 index1, u16 index2, usize numVertices) -> u16
//                            {
//         const u16 _small = Math::Min(index1, index2);
//         const u16 big = Math::Max(index1, index2);
//         largest = Math::Max(big, largest);
//         const u64 i = _small * numVertices + big;
//         if (auto it = midpointCache.Find(i); it != midpointCache.end())
//         {
//             return it->second;
//         }
//         const auto pNew = Math::Point3{vertices[index1].pos} * 0.5f +
//                           Math::Point3{vertices[index2].pos} * 0.5f;
//         const auto ret = static_cast<u16>(vertices.Size());
//         vertices.Append({.pos = pNew, .uvX = 0.0f, .normal = {}, .uvY =
//         0.0f}); midpointCache.Insert(i, ret); return ret;
//     };
//
//     auto subdivide = [&indices, &midpointCache, &vertices, &getMidpoint]() {
//         const usize numVertices = vertices.Size();
//         const usize numIndices = indices.Size();
//         midpointCache.Clear();
//         for (usize i = 0; i < numIndices; i += 3)
//         {
//             const u16 i0 = indices[i];
//             const u16 i1 = indices[i + 1];
//             const u16 i2 = indices[i + 2];
//
//             const u16 m0 = getMidpoint(i0, i1, numVertices);
//             const u16 m1 = getMidpoint(i1, i2, numVertices);
//             const u16 m2 = getMidpoint(i0, i2, numVertices);
//
//             // Create first triangle in place
//             indices[i + 1] = m0;
//             indices[i + 2] = m2;
//
//             indices.Append(m0);
//             indices.Append(i1);
//             indices.Append(m1);
//
//             indices.Append(m0);
//             indices.Append(m1);
//             indices.Append(m2);
//
//             indices.Append(m1);
//             indices.Append(i2);
//             indices.Append(m2);
//         }
//     };
//
//     for (int i = 0; i < subdivisions; i++)
//         subdivide();
//
//     for (Vertex& vertex : vertices)
//     {
//         const Float3 normalized = Math::Normalized(Math::Dir3{vertex.pos});
//         const float theta = Math::ATan2(normalized.z, normalized.x);
//         const float phi = Math::ACos(normalized.y);
//         const float u = (theta + Math::Pi) * Math::InvPi2;
//         const float v = phi * Math::InvPi2;
//         vertex.pos = normalized;
//         vertex.normal = normalized;
//         vertex.uvX = u;
//         vertex.uvY = v;
//     }
//
//     return {Move(vertices), Move(indices)};
// }
//
// CPUGeometry BuildGrid(float width, float depth, int xCells, int zCells)
// {
//     ASSERT(xCells > 0 && zCells > 0);
//
//     DynArray<Vertex> vertices{};
//     DynArray<u16> indices{};
//
//     vertices.Reserve((xCells + 1) * (zCells + 1));
//     indices.Reserve(xCells * zCells * 6);
//
//     const float xStep = width / static_cast<float>(xCells);
//     const float zStep = depth / static_cast<float>(zCells);
//
//     const float xBegin = -width * 0.5f;
//     const float zBegin = -depth * 0.5f;
//
//     for (int i = 0; i <= xCells; i++)
//     {
//         const float x = xBegin + xStep * i;
//         const float u = static_cast<float>(i) / static_cast<float>(xCells);
//         for (int j = 0; j <= zCells; j++)
//         {
//             const float z = zBegin + zStep * j;
//             const float v = static_cast<float>(j) /
//             static_cast<float>(zCells); vertices.AppendInPlace(Float3{.x = x,
//             .y = 0.0f, .z = z}, u,
//                                    Float3{0.0f, 1.0f, 0.0f}, v);
//         }
//     }
//
//     for (u16 i = 0; i < xCells; i++)
//     {
//         const auto curRowIndex = static_cast<u16>(i * (zCells + 1));
//         const auto nextRowIndex = static_cast<u16>(curRowIndex + zCells + 1);
//         for (u16 j = 0; j < zCells; j++)
//         {
//             indices.Append(curRowIndex + j + 1);
//             indices.Append(nextRowIndex + j);
//             indices.Append(curRowIndex + j);
//
//             indices.Append(curRowIndex + j + 1);
//             indices.Append(nextRowIndex + j + 1);
//             indices.Append(nextRowIndex + j);
//         }
//     }
//
//     return {Move(vertices), Move(indices)};
// }
//
// CPUPatchGeometry BuildPatchGrid(float width, float depth, u32 patchesX,
//                                 u32 patchesZ)
// {
//     const float dx = width / patchesX;
//     const float dz = depth / patchesZ;
//
//     const u32 verticesX = patchesX + 1;
//     const u32 verticesZ = patchesZ + 1;
//
//     DynArray<Float3> vertices(verticesX * verticesZ);
//     ASSERT(vertices.Size() < UINT16_MAX);
//
//     for (u32 z = 0; z < verticesZ; z++)
//     {
//         for (u32 x = 0; x < verticesX; x++)
//         {
//             vertices[z * verticesX + x] = {x * dx - width * 0.5f, 0.0f,
//                                            z * dz - depth * 0.5f};
//         }
//     }
//
//     DynArray<u16> indices(patchesX * patchesZ * 4);
//     u32 i = 0;
//     for (u32 z = 0; z < patchesZ; z++)
//     {
//         for (u32 x = 0; x < patchesX; x++)
//         {
//             indices[i++] = static_cast<u16>((z + 1) * verticesX + x);
//             indices[i++] = static_cast<u16>((z + 1) * verticesX + x + 1);
//             indices[i++] = static_cast<u16>(z * verticesX + x);
//             indices[i++] = static_cast<u16>(z * verticesX + x + 1);
//         }
//     }
//
//     return {Move(vertices), Move(indices)};
// }
// } // namespace GeometryBuilder
