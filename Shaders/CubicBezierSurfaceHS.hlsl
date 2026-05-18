#include "Common.hlsli"

struct VertexOut
{
    float3 posWorld : POSITION;
};

struct HullOut
{
    float3 posWorld : POSITION;
};

struct PatchTess
{
    float edgeTess[4] : SV_TessFactor;
    float insideTess[2] : SV_InsideTessFactor;
};

PatchTess ConstantHS(InputPatch<VertexOut, 16> patch, uint patchID : SV_PrimitiveID)
{
    PatchTess pt;
    [unroll]
    for (int i = 0; i < 4; i++)
        pt.edgeTess[i] = 25.0f;
    [unroll]
    for (int i = 0; i < 2; i++)
        pt.insideTess[i] = 25.0f;
    return pt;
}

[domain("quad")]
[partitioning("integer")]
[outputtopology("triangle_cw")]
[outputcontrolpoints(16)]
[patchconstantfunc("ConstantHS")]
[maxtessfactor(25.0f)]
HullOut HS(InputPatch<VertexOut, 16> patch, uint i : SV_OutputControlPointID, uint patchID : SV_PrimitiveID)
{
    HullOut hout;
    hout.posWorld = patch[i].posWorld;
    return hout;
}
