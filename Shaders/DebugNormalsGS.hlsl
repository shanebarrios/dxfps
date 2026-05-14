#include "Common.hlsli"

struct VertexOut
{
    float3 pos : POSITION;
};

struct GeoOut
{
    float4 posH : SV_POSITION;
};

[maxvertexcount(2)]
void GS(triangle VertexOut gin[3], inout LineStream<GeoOut> lineStream)
{
    float3 center = (gin[0].pos + gin[1].pos + gin[2].pos) / 3.0f;
    float3 edge1 = gin[1].pos - gin[0].pos;
    float3 edge2 = gin[2].pos - gin[0].pos;

    float3 n = normalize(cross(edge1, edge2));

    GeoOut p0;
    p0.posH = mul(float4(center, 1.0f), gFrameConstants.viewProj);
    lineStream.Append(p0);
    
    GeoOut p1;
    p1.posH = mul(float4(center + n, 1.0f), gFrameConstants.viewProj);
    lineStream.Append(p1);
}
