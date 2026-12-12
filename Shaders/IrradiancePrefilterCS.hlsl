#include "Common.hlsli"

static const int THREAD_COUNT = 256;
static const uint SH_SAMPLE_RESOLUTION = 32;
groupshared float3 gCache[THREAD_COUNT][SH_BASIS_COUNT];

static const float As[] = { 3.141593f, 2.094395f, 2.094395f, 2.094395f, 0.785398f, 0.785398f, 0.785398f, 0.785398f, 0.785398f };

cbuffer IrradiancePrefilterConstants : register(b0)
{
	uint cubeTex;
	uint outSH;
    float exposure;
};

float A(float u, float v)
{
	return atan2(u * v, sqrt(u * u + v * v + 1));
}
// https://www.rorydriscoll.com/2012/01/15/cubemap-texel-solid-angle/
float CalculateSubtendedAngle(float u, float v, float invResolution)
{
	const float u0 = u - invResolution;
	const float u1 = u + invResolution;
	const float v0 = v - invResolution;
	const float v1 = v + invResolution;
	return A(u1, v1) - A(u0, v1) - A(u1, v0) + A(u0, v0);
}

float3 GetNormalizedFaceDir(uint faceInd, float u, float v)
{
	float3 dir;
	switch (faceInd)
	{
		case 0:
			dir = float3(1.0f, -v, -u);
			break;
		case 1:
			dir = float3(-1.0f, -v, u);
			break;
		case 2:
			dir = float3(u, 1.0f, v);
			break;
		case 3:
			dir = float3(u, -1.0f, -v);
			break;
		case 4:
			dir = float3(u, -v, 1.0f);
			break;
		default:
			dir = float3(-u, -v, -1.0f);
	}
	
	return normalize(dir);
}

// Only runs with one thread group because we assume the map is low res
[numthreads(THREAD_COUNT, 1, 1)]
void CS(uint groupIndex : SV_GroupIndex)
{
	float3 sum[SH_BASIS_COUNT];
	for (uint i = 0; i < SH_BASIS_COUNT; i++)
	{
		sum[i] = 0;
	}

	TextureCube<float4> tex = ResourceDescriptorHeap[cubeTex];
    uint width, height, mipCount;
    tex.GetDimensions(0, width, height, mipCount);

    const uint sampleResolution = min(SH_SAMPLE_RESOLUTION, width);
    const uint mipLevel = clamp(firstbithigh(width / sampleResolution), 0, mipCount - 1);

    const uint faceTexelCount = sampleResolution * sampleResolution;
    const uint texelCount = faceTexelCount * 6;
    const float invResolution = 1.0f / sampleResolution;
	
	for (uint i = groupIndex; i < texelCount; i += THREAD_COUNT)
	{
		const uint face = i / faceTexelCount;
		const uint index = i % faceTexelCount;
		const uint x = index % sampleResolution;
		const uint y = index / sampleResolution;
		
		const float u = 2.0f * (x + 0.5f) * invResolution - 1.0f;
		const float v = 2.0f * (y + 0.5f) * invResolution - 1.0f;

		const float dw = CalculateSubtendedAngle(u, v, invResolution);
		const float3 dir = GetNormalizedFaceDir(face, u, v);
		
		const float3 L = tex.SampleLevel(gSamplerPointClamp, dir, mipLevel).rgb * exposure;

        float Y[SH_BASIS_COUNT];
		SHBasis(dir, Y);

		for (uint j = 0; j < SH_BASIS_COUNT; j++)
		{
			sum[j] += L * Y[j] * dw;
		}
	}

	for (uint i = 0; i < SH_BASIS_COUNT; i++)
	{
		gCache[groupIndex][i] = sum[i];
	}
	
	GroupMemoryBarrierWithGroupSync();
	
	for (uint i = 128; i > 0; i >>= 1)
	{
		if (groupIndex < i)
		{
			for (uint j = 0; j < SH_BASIS_COUNT; j++)
			{
				gCache[groupIndex][j] += gCache[groupIndex + i][j];
			}
		}
		GroupMemoryBarrierWithGroupSync();
	}
	
	RWStructuredBuffer<float4> outSHBuf = ResourceDescriptorHeap[outSH];
	if (groupIndex < SH_BASIS_COUNT)
	{
		outSHBuf[groupIndex] = As[groupIndex] * float4(gCache[0][groupIndex], 0);
	}
}
