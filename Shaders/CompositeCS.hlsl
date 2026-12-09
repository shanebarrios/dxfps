#include "Common.hlsli"

static const uint N = 16;

cbuffer CompositeConstants : register(b0)
{
	uint gDiffuseTex;
	uint gSpecularTex;
	uint gAlbedoTex;
	uint gOutTex;
};

[numthreads(N, N, 1)]
void CS(uint3 dispatchID : SV_DispatchThreadID)
{
	RWTexture2D<float4> output = ResourceDescriptorHeap[gOutTex];
	
	uint width, height;
	output.GetDimensions(width, height);
	if (dispatchID.x >= width || dispatchID.y >= height)
		return;
	
	Texture2D<float4> diffuseTex = ResourceDescriptorHeap[gDiffuseTex];
	Texture2D<float4> specularTex = ResourceDescriptorHeap[gSpecularTex];
	Texture2D<float4> albedoTex = ResourceDescriptorHeap[gAlbedoTex];
	
	const float4 diffuse = diffuseTex.Load(int3(dispatchID.xy, 0));
	const float4 specular = specularTex.Load(int3(dispatchID.xy, 0));
	const float4 albedo = albedoTex.Load(int3(dispatchID.xy, 0));
	
	output[dispatchID.xy] = float4(diffuse.xyz * albedo.xyz + specular.xyz, 1.0f);
}