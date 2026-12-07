#include "Common.hlsli"

static const uint N = 16;

cbuffer ToneMapConstants : register(b0)
{
    uint gInTex;
    uint gOutTex;
};

float3 ACESFilm(float3 x)
{
    float a = 2.51f;
    float b = 0.03f;
    float c = 2.43f;
    float d = 0.59f;
    float e = 0.14f;
    return saturate((x * (a * x + b)) / (x * (c * x + d) + e));
}

float3 LinearToSRGB(float3 color)
{
    float3 lo = color * 12.92f;
    float3 hi = 1.055f * pow(color, 1.0f / 2.4f) - 0.055f;
    return select(color <= 0.0031308f, lo, hi); 
}

[numthreads(N, N, 1)]
void CS(uint3 dispatchID : SV_DispatchThreadID)
{
    Texture2DMS<float4> input = ResourceDescriptorHeap[gInTex];
    RWTexture2D<float4> output = ResourceDescriptorHeap[gOutTex];
    
    uint width, height;
    output.GetDimensions(width, height);
    
    if (dispatchID.x >= width || dispatchID.y >= height)
        return;
    
    uint inWidth, inHeight, sampleCount;
    input.GetDimensions(inWidth, inHeight, sampleCount);
    
    float4 sum = 0.0f;
    for (uint i = 0; i < sampleCount; i++)
    {
        float4 hdrColor = input.Load(int2(dispatchID.xy), i);
        sum += float4(ACESFilm(hdrColor.rgb), hdrColor.a);
    }
    float4 result = sum / sampleCount;
    result.rgb = LinearToSRGB(result.rgb);
    output[dispatchID.xy] = result;
}