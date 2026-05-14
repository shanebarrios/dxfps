#include "Common.hlsli"

struct VertexOut
{
    float3 center : POSITION;
    float2 size : SIZE;
    uint tex : TEXTURE;
};

struct GeoOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
    uint tex : TEXTURE;
};

[maxvertexcount(4)]
void GS(point VertexOut gin[1], inout TriangleStream<GeoOut> triStream)
{
    VertexOut p = gin[0];

    float3 up = float3(0.0f, 1.0f, 0.0f);
    float3 look = gFrameConstants.eyePos.xyz - p.center;
    look.y = 0.0f;
    look = normalize(look);
    float3 right = cross(up, look);

    float halfWidth = 0.5f * p.size.x;
    float halfHeight = 0.5f * p.size.y;

    float4 vertices[4];
    vertices[0] = float4(p.center + halfWidth * right - halfHeight * up, 1.0f);
    vertices[1] = float4(p.center + halfWidth * right + halfHeight * up, 1.0f);
    vertices[2] = float4(p.center - halfWidth * right - halfHeight * up, 1.0f);
    vertices[3] = float4(p.center - halfWidth * right + halfHeight * up, 1.0f);

    float2 uvs[4] = 
    {
        float2(0.0f, 1.0f),
        float2(0.0f, 0.0f),
        float2(1.0f, 1.0f),
        float2(1.0f, 0.0f)
    };

    for (int i = 0; i < 4; i++) 
    {
        GeoOut geoOut;
        geoOut.posH = mul(vertices[i], gFrameConstants.viewProj);
        geoOut.posWorld = vertices[i].xyz;
        geoOut.normal = look;
        geoOut.uv = uvs[i];
        geoOut.tex = p.tex;
        triStream.Append(geoOut);
    }
}
