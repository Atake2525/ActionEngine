#include "Fullscreen.hlsli"

Texture2D<float> gDepth : register(t2);
cbuffer SpeedPost : register(b5)
{
    float2 gInverseSize;
    float2 gCenter;

    float gAspect;
    float gSpeed;
    float gDistortion;
    float gRadialBlur;

    float gPeripheralBlur;
    float gPeripheralRadius;
    float gInnerRadius;
    float gOuterRadius;

    float gBloomThreshold;
    float gBloomStrength;
    float gBloomRadius;
    float gMotionScale;

    row_major float4x4 gInverseViewProjection;
    row_major float4x4 gPreviousViewProjection;
};

float3 ReadScene(float2 uv)
{
    return gTexture.SampleLevel(gSampler, uv, 0.0f).rgb;
}

// 画面中心は0、外側は1
float PeripheralMask(float2 uv)
{
    float2 offset = uv - gCenter;
    offset.x *= gAspect;

    float radius = length(offset);

    return smoothstep(
        gInnerRadius,
        max(gOuterRadius, gInnerRadius + 0.001f),
        radius);
}

// 外側ほど画像を引き伸ばす
float2 DistortUV(float2 uv, float mask)
{
    float2 offset = uv - gCenter;
    float2 corrected = offset * float2(gAspect, 1.0f);

    float radiusSquared = dot(corrected, corrected);

    float amount =
        gDistortion * gSpeed * mask * radiusSquared;

    return gCenter + offset / (1.0f + amount);
}

// カメラ移動による「現在UV - 前フレームUV」
float2 CameraVelocity(float2 uv)
{
    if (gMotionScale <= 0.0f)
    {
        return float2(0.0f, 0.0f);
    }

    uint width, height;
    gDepth.GetDimensions(width, height);

    int2 pixel = clamp(
        int2(uv * float2(width, height)),
        int2(0, 0),
        int2(width, height) - 1);

    float depth = gDepth.Load(int3(pixel, 0));

    // この簡易版では背景の空はモーションブラー対象外
    if (depth >= 0.999999f)
    {
        return float2(0.0f, 0.0f);
    }

    // DirectXのNDC : XY=-1～1、Z=0～1
    float4 currentNdc = float4(
        uv.x * 2.0f - 1.0f,
        1.0f - uv.y * 2.0f,
        depth,
        1.0f);

    float4 world = mul(currentNdc, gInverseViewProjection);

    if (abs(world.w) < 0.00001f)
    {
        return float2(0.0f, 0.0f);
    }

    world /= world.w;

    float4 previousClip =
        mul(world, gPreviousViewProjection);

    if (previousClip.w <= 0.00001f)
    {
        return float2(0.0f, 0.0f);
    }

    float2 previousNdc =
        previousClip.xy / previousClip.w;

    float2 previousUV = float2(
        previousNdc.x * 0.5f + 0.5f,
        0.5f - previousNdc.y * 0.5f);

    float2 velocity = (uv - previousUV) * gMotionScale;

    // 激しい視点操作でも最大24pxに制限
    float pixelLength = length(velocity / gInverseSize);
    velocity *= min(1.0f, 24.0f / max(pixelLength, 0.0001f));

    return velocity;
}

float3 MotionBlur(float2 uv, float2 velocity)
{
    if (dot(velocity, velocity) < 0.00000001f)
    {
        return ReadScene(uv);
    }

    const int sampleCount = 12;
    float3 sum = float3(0.0f, 0.0f, 0.0f);

    [unroll]
    for (int i = 0; i < sampleCount; ++i)
    {
        float t = float(i) / float(sampleCount - 1);

        // 現在位置から前フレーム方向へ読む
        sum += ReadScene(uv - velocity * t);
    }

    return sum / float(sampleCount);
}

// 5×5ガウシアン
static const float kWeights[5] =
{
    1.0f, 4.0f, 6.0f, 4.0f, 1.0f
};

float3 GaussianBlur(float2 uv, float radiusPixels)
{
    float3 sum = float3(0.0f, 0.0f, 0.0f);

    [unroll]
    for (int y = -2; y <= 2; ++y)
    {
        [unroll]
        for (int x = -2; x <= 2; ++x)
        {
            float weight =
                kWeights[x + 2] * kWeights[y + 2];

            float2 offset =
                float2(x, y) * gInverseSize *
                (radiusPixels * 0.5f);

            sum += ReadScene(uv + offset) * weight;
        }
    }

    return sum / 256.0f;
}

float3 ExtractBright(float3 color)
{
    float luminance =
        dot(color, float3(0.2126f, 0.7152f, 0.0722f));

    float amount =
        max(luminance - gBloomThreshold, 0.0f);

    return color * amount / max(luminance, 0.0001f);
}

float3 Bloom(float2 uv)
{
    float3 sum = float3(0.0f, 0.0f, 0.0f);

    [unroll]
    for (int y = -2; y <= 2; ++y)
    {
        [unroll]
        for (int x = -2; x <= 2; ++x)
        {
            float weight =
                kWeights[x + 2] * kWeights[y + 2];

            float2 offset =
                float2(x, y) * gInverseSize *
                (gBloomRadius * 0.5f);

            // 明部抽出してからぼかす
            float3 bright =
                ExtractBright(ReadScene(uv + offset));

            sum += bright * weight;
        }
    }

    return sum / 256.0f;
}

PixelShaderOutput ShadingMotionBlur(VertexShaderOutput input)
{   
    float mask = PeripheralMask(input.texcoord);
    float2 uv = DistortUV(input.texcoord, mask);

    // 実際のカメラ移動によるブラー
    float2 velocity = CameraVelocity(uv);

    // 疾走感を強調する、中心から外への疑似的な流れを追加
    velocity +=
        (uv - gCenter) *
        gRadialBlur * gSpeed * mask;

    float3 color = MotionBlur(uv, velocity);

    // 中心を保護し、外側だけガウシアン画像を混ぜる
    float peripheralAmount =
        saturate(gPeripheralBlur * gSpeed * mask);

    if (peripheralAmount > 0.001f)
    {
        float3 blurred =
            GaussianBlur(uv, gPeripheralRadius);

        color = lerp(color, blurred, peripheralAmount);
    }

    if (gBloomStrength > 0.001f)
    {
        color += Bloom(uv) * gBloomStrength;
    }

    PixelShaderOutput output;
    output.color = (color, 1.0f);
    return output;
}