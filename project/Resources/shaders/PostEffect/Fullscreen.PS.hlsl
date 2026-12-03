
#include "GrayScale.PS.hlsl"
#include "Vignetting.PS.hlsl"
#include "BoxFilter.PS.hlsl"
#include "GaussianFilter.PS.hlsl"
#include "Dissolve.PS.hlsl"
#include "SpeedLine.PS.hlsl"
#include "MotionBlur.PS.hlsl"

PixelShaderOutput main(VertexShaderOutput input) {
    PixelShaderOutput output;
    output.color = gTexture.Sample(gSampler, input.texcoord);
    
    output = ShadingMotionBlur(input, output);
    
    //output = ShadingGrayscale(input, output);
    //output = ShadingVignette(input, output);
    //output = ShadingBoxFilter(input, output);
    //output = ShadingGaussianFilter(input, output);
    //output = ShadingDissolve(input, output);
    
    return output;
}