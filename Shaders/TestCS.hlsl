#include "Common.hlsli"

struct Constants
{
    uint inBuf1;
    uint inBuf2;
    uint outBuf;
};

ConstantBuffer<Constants> gConstants : register(b0);

[numthreads(64, 1, 1)]
void CS(int3 id : SV_DispatchThreadID)
{
    StructuredBuffer<int> in1 = ResourceDescriptorHeap[gConstants.inBuf1];
    StructuredBuffer<int> in2 = ResourceDescriptorHeap[gConstants.inBuf2];
    RWStructuredBuffer<int> out1 = ResourceDescriptorHeap[gConstants.outBuf];
    out1[id.x] = in1[id.x] + in2[id.x];
}
