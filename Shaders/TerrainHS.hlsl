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

PatchTess ConstantHS(InputPatch<VertexOut, 4> patch, uint patchID : SV_PrimitiveID)
{
    PatchTess pt;

    const float3 center = 0.25f * (patch[0].posWorld + patch[1].posWorld + patch[2].posWorld + patch[3].posWorld);
    const float d = distance(gFrameConstants.eyePos.xyz, center);

    const float near = 20.0f;
    const float far = 100.0f;
    const float tess = 64.0f * saturate((far - d) / (far - near));

    pt.edgeTess[0] = tess;
    pt.edgeTess[1] = tess;
    pt.edgeTess[2] = tess;
    pt.edgeTess[3] = tess;
    pt.insideTess[0] = tess;
    pt.insideTess[0] = tess;
    return pt;
}

[domain("quad")]
[partitioning("integer")]
[outputtopology("triangle_cw")]
[outputcontrolpoints(4)]
[patchconstantfunc("ConstantHS")]
[maxtessfactor(64.0f)]
HullOut HS(InputPatch<VertexOut, 4> patch, uint i : SV_OutputControlPointID, uint patchID : SV_PrimitiveID)
{
    HullOut hout;
    hout.posWorld = patch[i].posWorld;
    return hout;
}
