#include "Common.hlsli"

static const int N = 256;
static const int R = 2;
static const int CACHE_SIZE = N + 2 * R;
static const float WEIGHTS[] =
{
    0.0545f,
    0.2442f,
    0.4026f,
    0.2442f,
    0.0545f
};


groupshared float4 gCache[CACHE_SIZE];

cbuffer BlurConstants : register(b0)
{
    uint gInTex;
    uint gOutTex;
    uint gHorizontal;
};

[numthreads(N, 1, 1)]
void CS(uint groupIndex : SV_GroupIndex, uint3 groupID : SV_GroupID)
{
    Texture2D input = ResourceDescriptorHeap[gInTex];
    RWTexture2D<float4> output = ResourceDescriptorHeap[gOutTex];

    int width, height;
    input.GetDimensions(width, height);

    int2 direction;
    int2 begin;
    if (gHorizontal)
    {
        direction = int2(1, 0);
        begin = int2(groupID.x * N, groupID.y);
    }
    else
    {
        direction = int2(0, 1);
        begin = int2(groupID.y, groupID.x * N);
    }

    for (int i = groupIndex; i < CACHE_SIZE; i += N)
    {
        int2 coord = begin + direction * (i - R);
        coord = clamp(coord, int2(0, 0), int2(width - 1, height - 1));
        gCache[i] = input[coord];
    }

    GroupMemoryBarrierWithGroupSync();

    float4 pixel = 0.0f;
    for (int i = 0; i < R * 2 + 1; i++)
    {
        pixel += WEIGHTS[i] * gCache[groupIndex + i];
    }
    output[begin + direction * groupIndex] = pixel;
}
