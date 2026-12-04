#ifndef FULLSCREEN_HLSLI_INCLUDED
#define FULLSCREEN_HLSLI_INCLUDED

struct VertexShaderOutput
{
    float4 position : SV_POSITION;
    float2 texcoord : TEXCOORD0;
};

Texture2D<float4> gTexture : register(t0);
SamplerState gSampler : register(s0);

struct PixelShaderOutput
{
    float4 color : SV_TARGET0;
};

#endif