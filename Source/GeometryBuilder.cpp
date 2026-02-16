#include "GeometryBuilder.h"

namespace GeometryBuilder
{
CPUGeometry BuildCube()
{
    static constexpr Vertex staticVertices[] = {
        // Front face (-Z)
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
        { {-0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
        {  {0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        { {0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        // Back face (+Z)
        {  {0.5f, -0.5f, 0.5f},  {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {   {0.5f, 0.5f, 0.5f},  {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {  {-0.5f, 0.5f, 0.5f},  {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        { {-0.5f, -0.5f, 0.5f},  {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        // Left face (-X)
        { {-0.5f, -0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {  {-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        { {-0.5f, 0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        // Right face (+X)
        { {0.5f, -0.5f, -0.5f},  {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {  {0.5f, 0.5f, -0.5f},  {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        {   {0.5f, 0.5f, 0.5f},  {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {  {0.5f, -0.5f, 0.5f},  {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        // Top face (+Y)
        { {-0.5f, 0.5f, -0.5f},  {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
        {  {-0.5f, 0.5f, 0.5f},  {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
        {   {0.5f, 0.5f, 0.5f},  {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
        {  {0.5f, 0.5f, -0.5f},  {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        // Bottom face (-Y)
        { {-0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},
        { {0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
        {  {0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}}
    };

    static constexpr u16 staticIndices[] = {// Front face
                                            0, 1, 2, 0, 2, 3,
                                            // Back face
                                            4, 5, 6, 4, 6, 7,
                                            // Left face
                                            8, 9, 10, 8, 10, 11,
                                            // Right face
                                            12, 13, 14, 12, 14, 15,
                                            // Top face
                                            16, 17, 18, 16, 18, 19,
                                            // Bottom face
                                            20, 21, 22, 20, 22, 23};

    DynArray<Vertex> vertices(sizeof(staticVertices) / sizeof(Vertex));
    DynArray<u16> indices(sizeof(staticIndices) / sizeof(u16));

    std::memcpy(vertices.Data(), staticVertices, sizeof(staticVertices));
    std::memcpy(indices.Data(), staticIndices, sizeof(staticIndices));

    return {Move(vertices), Move(indices)};
}

CPUGeometry BuildTriangle()
{
    static constexpr Vertex staticVertices[] = {
        {{-0.5f, -0.5f, 0.0f}, {}, {}},
        {  {0.0f, 0.5f, 0.0f}, {}, {}},
        { {0.5f, -0.5f, 0.0f}, {}, {}}
    };

    static constexpr u16 staticIndices[] = {0, 1, 2};

    DynArray<Vertex> vertices(3);
    DynArray<u16> indices(3);
    std::memcpy(vertices.Data(), staticVertices, sizeof(staticVertices));
    std::memcpy(indices.Data(), staticIndices, sizeof(staticIndices));
    return {Move(vertices), Move(indices)};
}
} // namespace GeometryBuilder
