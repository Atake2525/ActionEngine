#ifndef MOTION_BLUR_INCLUDED
#define MOTION_BLUR_INCLUDED

#include "Fullscreen.hlsli"

Texture2D<float> gMotionDepth : register(t2);

cbuffer MotionBlurParams : register(b5)
{
    row_major float4x4 gInverseViewProjection;
    row_major float4x4 gPreviousViewProjection;

    float2 gInverseSize;
    float gStrength;
    float gExposureScale;

    uint gSampleCount;
    float gMaxBlurPixels;
    float2 gPadding;
};

PixelShaderOutput ShadingMotionBlur(
    VertexShaderOutput input,
    PixelShaderOutput output)
{
    if (gStrength <= 0.0f || gExposureScale <= 0.0f)
    {
        return output;
    }

    float2 uv = input.texcoord;

    uint width, height;
    gMotionDepth.GetDimensions(width, height);

    int2 pixel = clamp(
        int2(uv * float2(width, height)),
        int2(0, 0),
        int2(width, height) - 1);

    float depth = gMotionDepth.Load(int3(pixel, 0));

    // この版では空など、Depth未書き込みの部分は対象外
    if (depth >= 0.999999f)
    {
        return output;
    }

    // 現在の画面座標からワールド座標を復元
    float4 currentNdc = float4(
        uv.x * 2.0f - 1.0f,
        1.0f - uv.y * 2.0f,
        depth,
        1.0f);

    float4 worldPosition =
        mul(currentNdc, gInverseViewProjection);

    if (abs(worldPosition.w) < 0.00001f)
    {
        return output;
    }

    worldPosition /= worldPosition.w;

    // 同じ位置を前フレームのカメラで投影
    float4 previousClip =
        mul(worldPosition, gPreviousViewProjection);

    if (previousClip.w <= 0.00001f)
    {
        return output;
    }

    float2 previousNdc =
        previousClip.xy / previousClip.w;

    float2 previousUV = float2(
        previousNdc.x * 0.5f + 0.5f,
        0.5f - previousNdc.y * 0.5f);

    float2 velocity =
        (uv - previousUV) * gExposureScale;

    // ブラーの最大長を制限
    float pixelLength = length(velocity / gInverseSize);

    velocity *= min(
        1.0f,
        max(gMaxBlurPixels, 0.0f) /
        max(pixelLength, 0.0001f));

    if (dot(velocity, velocity) < 0.00000001f)
    {
        return output;
    }

    uint count = clamp(gSampleCount, 2u, 32u);
    float3 sum = float3(0.0f, 0.0f, 0.0f);

    [loop]
    for (uint i = 0; i < count; ++i)
    {
        float t = float(i) / float(count - 1);

        sum += gTexture.SampleLevel(
            gSampler,
            uv - velocity * t,
            0).rgb;
    }

    float3 blurred = sum / float(count);

    output.color.rgb = lerp(
        output.color.rgb,
        blurred,
        saturate(gStrength));

    return output;
}

#endif