#include "Common.hlsli" //

static const uint N = 16;
static const uint KERNEL_WIDTH = 25;

struct SSSKernel
{
    float4 values[KERNEL_WIDTH];
};

cbuffer SSSSConstants : register(b0)
{
    uint gDiffuseTex;
    uint gDepthTex;
    uint gOutputTex;
    uint gKernelBuffer;
    float2 gDir;
    uint gPad0;
    uint gPad1;
    float3 gSigmaMax;
};

float ProjToViewDepth(float projDepth)
{
    return gCamera.proj._43 / (projDepth - gCamera.proj._33);
}

[numthreads(N, N, 1)]
void CS(uint3 dispatchID : SV_DispatchThreadID)
{
    Texture2D<float4> diffuseTex = ResourceDescriptorHeap[gDiffuseTex];
    Texture2D<float> depthTex = ResourceDescriptorHeap[gDepthTex];
    RWTexture2D<float4> outTex = ResourceDescriptorHeap[gOutputTex];
    
    uint width, height;
    diffuseTex.GetDimensions(width, height);
    if (dispatchID.x >= width || dispatchID.y >= height)
        return;
    
    const float4 irradianceCenter = diffuseTex.Load(int3(dispatchID.xy, 0));
    const float sssFactor = irradianceCenter.a;
    if (sssFactor == 0.0f)
    {
        outTex[dispatchID.xy] = irradianceCenter;
        return;
    }
    
    const float2 uvCenter = (dispatchID.xy + 0.5f) / float2(width, height);
    
    const float projDepthCenter = depthTex.Load(int3(dispatchID.xy, 0));
    const float viewDepthCenter = ProjToViewDepth(projDepthCenter);
    
    const float uStepPerWorld = gCamera.proj._11 / (2.0f * viewDepthCenter);
    const float vStepPerWorld = gCamera.proj._22 / (2.0f * viewDepthCenter);
    
    const float2 stepUV = gDir * sssFactor * float2(uStepPerWorld, vStepPerWorld);
    
    float3 result = 0.0f;
    
    ConstantBuffer<SSSKernel> kernel = ResourceDescriptorHeap[gKernelBuffer];
    //static const float DEPTH_THRESHOLD = 0.01f; 
   
    for (uint i = 0; i < KERNEL_WIDTH; i++)
    {
        const float2 uv = uvCenter + kernel.values[i].a * stepUV;
        const float4 irradiance = diffuseTex.SampleLevel(gSamplerLinearClamp, uv, 0);
        const float projDepth = depthTex.SampleLevel(gSamplerPointClamp, uv, 0);
        const float viewDepth = ProjToViewDepth(projDepth);
        
        const float d = viewDepth - viewDepthCenter;
        const float3 x = d / (SQRT2 * gSigmaMax);
        
        const float3 depthScale = exp(-x * x);
        const float3 corrected = lerp(irradianceCenter.rgb, irradiance.rgb, depthScale); 
        result += corrected * kernel.values[i].rgb;
    }

    outTex[dispatchID.xy] = float4(result, sssFactor);
}