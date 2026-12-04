#ifndef MOTION_BLUR_INCLUDED
#define MOTION_BLUR_INCLUDED

#include "Fullscreen.hlsli"

// カメラの移動・回転による、画面上の移動量を使ったモーションブラー。
// 現在のUV + Depthからワールド座標を復元し、前フレームのカメラで投影する。
// その画面位置との差に沿って、現在のシーン画像gTextureを複数回読み、色を平均する。
// 前フレームのカラー画像は使わない。物体自体の移動やアニメーションの動きは考慮しない。

// t2: ステージ描画後、手の描画用にDepthをクリアする前に保存した奥行き画像。
// Depthはメートル単位の距離ではなく、投影後の0～1の値。
Texture2D<float> gMotionDepth : register(t2);

// b5: C++側の定数バッファから受け取る設定。メンバーの順番・配置をC++と揃える。
cbuffer MotionBlurParams : register(b5)
{
    // 現在のViewProjectionの逆行列。NDCからワールド座標を復元するために使う。
    // row_majorは、行列をC++側と同じ行単位のメモリ配置で読み取る指定。
    row_major float4x4 gInverseViewProjection;
    // 前フレームのViewProjection。同じワールド座標が以前どこに見えたかを求める。
    row_major float4x4 gPreviousViewProjection;

    // (1 / 入力画像の幅, 1 / 入力画像の高さ)。UVの移動量をピクセル単位へ直す際に使う。
    float2 gInverseSize;
    // 元の色とブラーの色の混合率。0なら元の色、1ならブラーの色をそのまま使う。
    float gStrength;
    // サンプリングする線分の長さの倍率。0.5なら画面上の移動量の半分の長さ。
    float gExposureScale;

    // 線分上で色を読む回数。多いほど滑らかになるが、画像の読み取り負荷も増える。
    uint gSampleCount;
    // 大きなカメラ移動などで過剰にぼけないよう、線分の長さをピクセル単位で制限する。
    float gMaxBlurPixels;
    // 末尾を16バイト単位に揃え、C++側の構造体と配置を一致させるための空き領域。
    float2 gPadding;
};

// inputは今描くピクセルの位置情報、outputはそのピクセルの現在の色。
// gTexture自体はこの関数で書き換わらないため、基本的に他の色補正より先に呼び出す。
PixelShaderOutput ShadingMotionBlur(
    VertexShaderOutput input,
    PixelShaderOutput output)
{
    // 効果が無効なら、座標変換や追加サンプリングをせずに元の色を返す。
    if (gStrength <= 0.0f || gExposureScale <= 0.0f)
    {
        return output;
    }

    // UVは画像左上が(0, 0)、右下が(1, 1)。解像度に依存しない画像上の位置。
    float2 uv = input.texcoord;

    // 1. 今のピクセルに対応するDepthを取得する。
    uint width, height;
    gMotionDepth.GetDimensions(width, height);

    // UVに解像度を掛けて整数のピクセル番号へ変換する。
    // UVが1になった場合も画像外を読まないよう、最大値を幅・高さの「-1」に制限する。
    int2 pixel = clamp(
        int2(uv * float2(width, height)),
        int2(0, 0),
        int2(width, height) - 1);

    // Loadは整数座標の値を補間せずに読む。int3の最後の0はMipレベル0の指定。
    float depth = gMotionDepth.Load(int3(pixel, 0));

    // 現在のDepth設定ではクリア値が1。空などの未書き込み部分と最遠方は対象外にする。
    if (depth >= 0.999999f)
    {
        return output;
    }

    // 2. UVとDepthをNDCへ変換し、逆行列でワールド座標を復元する。
    // NDCのX・Yは画面内で-1～1。Xは0～1から範囲変換し、Yは範囲変換と上下反転を行う。
    // DirectXのNDCのZは0～1なので、取得したDepthをそのまま使う。
    // 最後の1は、行列で変換するための同次座標のw。
    float4 currentNdc = float4(
        uv.x * 2.0f - 1.0f,
        1.0f - uv.y * 2.0f,
        depth,
        1.0f);

    float4 worldPosition =
        mul(currentNdc, gInverseViewProjection);

    // 次のw除算が不安定になる場合は、このピクセルの処理を中止する。
    if (abs(worldPosition.w) < 0.00001f)
    {
        return output;
    }

    // 同次座標をwで割り、通常のワールド座標(x, y, z, 1)へ戻す。
    worldPosition /= worldPosition.w;

    // 3. 復元したワールド座標を、前フレームのカメラで投影する。
    // ここで得られるのはwで割る前のクリップ座標。
    float4 previousClip =
        mul(worldPosition, gPreviousViewProjection);

    // 前フレームのカメラの後ろにある点や、投影が不安定な点は処理しない。
    if (previousClip.w <= 0.00001f)
    {
        return output;
    }

    // 透視除算で前フレームのNDCを求める。
    float2 previousNdc =
        previousClip.xy / previousClip.w;

    // NDCからUVへ戻す。Xは-1～1を0～1へ、Yはさらに上下を反転する。
    float2 previousUV = float2(
        previousNdc.x * 0.5f + 0.5f,
        0.5f - previousNdc.y * 0.5f);

    // 4. 「現在UV - 前フレームUV」で画面上の移動方向と距離を求める。
    // velocityはワールドの移動速度ではなく、サンプリングに使うUV単位の変位。
    float2 velocity =
        (uv - previousUV) * gExposureScale;

    // 逆解像度で割ると、UV単位の変位をピクセル単位へ変換できる。
    float pixelLength = length(velocity / gInverseSize);

    // 最大長以内なら倍率1、超えた場合は最大長まで縮める。方向は変えない。
    // 分母の下限を設けるのは、移動量0でのゼロ除算を避けるため。
    velocity *= min(
        1.0f,
        max(gMaxBlurPixels, 0.0f) /
        max(pixelLength, 0.0001f));

    // 自分自身との内積は長さの2乗。ほぼ動いていなければ画像の追加読み取りを省略する。
    if (dot(velocity, velocity) < 0.00000001f)
    {
        return output;
    }

    // 5. 現在位置から過去の位置に向かう線分上で色を読み、平均する。
    // 下限2は(count - 1)でのゼロ除算を防ぎ、上限32はサンプリング負荷を制限する。
    uint count = clamp(gSampleCount, 2u, 32u);
    float3 sum = float3(0.0f, 0.0f, 0.0f);

    // [loop]は、ループ形式で実行することをコンパイラへ伝える指定。
    [loop]
    for (uint i = 0; i < count; ++i)
    {
        // tは0～1。最初は現在位置、最後はvelocityの長さだけ戻った位置になる。
        float t = float(i) / float(count - 1);

        // 前フレーム方向へ戻るため、現在UVからvelocityを引く。
        // SampleLevelの最後の0はMipレベル0。現在のシーン画像のRGBを読み取る。
        sum += gTexture.SampleLevel(
            gSampler,
            uv - velocity * t,
            0).rgb;
    }

    // 読み取った色の合計を回数で割り、ブラーの色を作る。
    float3 blurred = sum / float(count);

    // 6. 元の色とブラーの色を混ぜる。lerp(a, b, t) = a * (1 - t) + b * t。
    // saturateで混合率を0～1へ収める。.rgbだけを更新し、元のアルファ値は維持する。
    output.color.rgb = lerp(
        output.color.rgb,
        blurred,
        saturate(gStrength));

    return output;
}

#endif
