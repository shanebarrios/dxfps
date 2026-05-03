#pragma once

#include "Lib/Types.h"
#include "Graphics/RenderCommon.h"

namespace GeometryBuilder
{
CPUGeometry BuildCube();

CPUGeometry BuildTriangle();

CPUGeometry BuildCylinder(float r1, float r2, float h, int stacks, int slices);

CPUGeometry BuildGeosphere(int subdivisions);

CPUGeometry BuildGrid(float width, float depth, int xCells, int zCells);
} // namespace GeometryBuilder
