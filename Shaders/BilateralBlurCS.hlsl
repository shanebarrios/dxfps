#include "Common.hlsli"

static const int N = 16;
static const int R = 2;
static const int CACHE_WIDTH = N + 2 * R;
static const int CACHE_SIZE = CACHE_WIDTH * CACHE_WIDTH;

groupshared float4 gCache[CACHE_SIZE];

cbuffer BlurConstants : register(b0)
{
    uint gInTex;
    uint gOutTex;
    float sigmaD;
    float sigmaS;
};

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
            gCache[y * CACHE_WIDTH + x] = input[coord];
        }
    }

    GroupMemoryBarrierWithGroupSync();

    const int2 cacheIndex = int2(R, R) + groupThreadID.xy;
    const float4 iCur = gCache[cacheIndex.y * CACHE_WIDTH + cacheIndex.x];

    float4 pixel = 0.0f;
    float normalization = 0.0f;

    for (int deltaX = -R; deltaX <= R; deltaX++)
    {
        for (int deltaY = -R; deltaY <= R; deltaY++)
        {
            const int2 otherIndex = cacheIndex + int2(deltaX, deltaY);
            const float4 iOther = gCache[otherIndex.y * CACHE_WIDTH + otherIndex.x];
            const float intensityDist = distance(iCur, iOther);
            const float coordDist = length(int2(deltaX, deltaY));
            const float tmp = Gaussian(intensityDist, sigmaS) * Gaussian(coordDist, sigmaD);
            pixel += tmp * iOther;
            normalization += tmp;
        }
    }

    pixel /= normalization;
    output[dispatchID.xy] = pixel;
}
