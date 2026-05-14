#include "Common.hlsli"

struct GeoOut
{
    float4 posH : SV_POSITION;
};

float4 PS(GeoOut gout) : SV_TARGET
{
    return float4(1.0f, 0.0f, 0.0f, 1.0f);
}
