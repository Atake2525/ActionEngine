#include "Fullscreen.hlsli"
#pragma once

struct Grayscale
{
    float grayscaleIntensity;
    float3 toneColor;
    float alpha;
};
ConstantBuffer<Grayscale> gGrayscale : register(b0);

PixelShaderOutput ShadingGrayscale(VertexShaderOutput input, PixelShaderOutput output)
{
    float value = dot(output.color.rbg, float3(0.2125f, 0.7154f, 0.0721f));
    
    float3 gray = value * float3(gGrayscale.toneColor.x, gGrayscale.toneColor.y, gGrayscale.toneColor.z);
    
    output.color.rgb = lerp(output.color.rgb, gray, gGrayscale.grayscaleIntensity);
    output.color.a = gGrayscale.alpha;
   

    return output;
}