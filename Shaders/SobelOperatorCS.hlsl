#include "Common.hlsli"

static const int N = 16;
static const int R = 1;
static const int CACHE_WIDTH = N + 2 * R; 

static const float KERNEL_HORIZONTAL[3][3] = 
{
    {-1.0f, 0.0f, 1.0f},
    {-2.0f, 0.0f, 2.0f},
    {-1.0f, 0.0f, 1.0f}
};

static const float KERNEL_VERTICAL[3][3] =
{
    {-1.0f, -2.0f, -1.0f},
    {0.0f, 0.0f, 0.0f},
    {1.0f, 2.0f, 1.0f}
};

groupshared float4 gCache[CACHE_WIDTH][CACHE_WIDTH];

cbuffer SobelConstants : register(b0)
{
    uint gInTex;    
    uint gOutTex;
};

float CalcLuminance(float3 color)
{
    return dot(color, float3(0.299f, 0.587f, 0.114f));
}

[numthreads(N, N, 1)]
void CS(uint3 groupThreadID : SV_GroupThreadID, uint3 groupID : SV_GroupID, uint3 dispatchID : SV_DispatchThreadID)
{
    Texture2D input = ResourceDescriptorHeap[gInTex];
    RWTexture2D<float4> output = ResourceDescriptorHeap[gOutTex];
    
    int width, height;
    input.GetDimensions(width, height);

    for (int x = groupThreadID.x; x < CACHE_WIDTH; x += N)
    {
        for (int y = groupThreadID.y; y < CACHE_WIDTH; y += N)
        {
            const int2 coord = clamp(groupID.xy * N + int2(x - R, y - R), int2(0, 0), int2(width - 1, height - 1));
            gCache[y][x] = input[coord];
        }
    }

    GroupMemoryBarrierWithGroupSync();

    const int2 cacheCenterIndex = int2(R, R) + groupThreadID.xy;
    float4 horizDeriv = 0.0f;
    float4 verticalDeriv = 0.0f;

    [unroll]
    for (int dy = -R; dy <= R; dy++)
    {
        [unroll]
        for (int dx = -R; dx <= R; dx++)
        {
            const int2 cacheIndex = cacheCenterIndex + int2(dx, dy);
            const float4 val = gCache[cacheIndex.y][cacheIndex.x];
            horizDeriv += KERNEL_HORIZONTAL[dy + R][dx + R] * val;
            verticalDeriv += KERNEL_VERTICAL[dy + R][dx + R] * val;
        }
    }

    const float4 mag = sqrt(horizDeriv * horizDeriv + verticalDeriv * verticalDeriv);
    output[dispatchID.xy] = 1.0f - saturate(CalcLuminance(mag.rgb));
}
