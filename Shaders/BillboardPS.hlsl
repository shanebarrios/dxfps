#include "Common.hlsli"

struct GeoOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
    uint tex : TEXTURE;
};

float4 PS(GeoOut gout) : SV_TARGET
{
    SampledState sampleState;
    float4 samp = SampleOptional4(gout.tex, gSamplerAnisotropicWrap, gout.uv);

    clip(samp.w - 0.1f);

    sampleState.specular = sampleState.diffuse = sampleState.ambient = samp;
    sampleState.shininess = 32.0f; 

    float3 normal = normalize(gout.normal);
    float3 toEye = normalize(gFrameConstants.eyePos.xyz - gout.posWorld);

    float3 color = Phong(sampleState, gout.posWorld, normal, toEye);

    return float4(color, 1.0f);
}
