#pragma pack_matrix(row_major)

struct FrameConstants
{
    float4x4 view;
    float4x4 invView;
    float4x4 proj;
    float4x4 invProj;
    float4x4 viewProj;
    float4x4 invViewProj;
    float4 viewPos;
    float2 renderTargetSize;
    float2 invRenderTargetSize;
    float nearZ;
    float farZ;
    float totalTime;
    float deltaTime;
};

struct ObjectConstants
{
    float4x4 world;
};

struct VertexIn
{
    float3 pos : POSITION;
    float3 normal : NORMAL;
    float2 uv : UV;
};

struct VertexOut
{
    float4 pos : SV_POSITION;
    float3 normal : TEXCOORD0;
};

ConstantBuffer<FrameConstants> gFrameConstants : register(b1);
ConstantBuffer<ObjectConstants> gObjectConstants : register(b0);

VertexOut VS(VertexIn vin)
{
    VertexOut vout;
    vout.pos = mul(float4(vin.pos, 1.0f), gFrameConstants.viewProj);
    vout.normal = vin.normal;
    return vout;
}

float4 PS(VertexOut vout) : SV_TARGET
{
    return float4(normalize(vout.normal) * 0.5f + 0.5f, 1.0f);
}
