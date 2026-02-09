struct Matrices
{
    float4x4 worldViewProj;
};

ConstantBuffer<Matrices> g_matrices : register(b0);

void VS(float3 iPos : POSITION, float4 iColor : COLOR, 
        out float4 oPos : SV_POSITION, out float4 oColor : COLOR)
{
   oPos = mul(g_matrices.worldViewProj, float4(iPos, 1.0f));
   oColor = iColor;
}

float4 PS(float4 pos : SV_POSITION, float4 color : COLOR) : SV_TARGET
{
    return color;
}
