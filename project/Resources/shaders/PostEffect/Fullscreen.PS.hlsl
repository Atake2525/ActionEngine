
#include "GrayScale.PS.hlsl"
#include "Vignetting.PS.hlsl"
#include "BoxFilter.PS.hlsl"
#include "GaussianFilter.PS.hlsl"
#include "Dissolve.PS.hlsl"
#include "SpeedLine.PS.hlsl"


PixelShaderOutput main(VertexShaderOutput input) {
    PixelShaderOutput output;
    output.color = gTexture.Sample(gSampler, input.texcoord);
    
    output = ShadingGrayscale(input, output);
    output = ShadingVignette(input, output);
    output = ShadingBoxFilter(input, output);
    output = ShadingGaussianFilter(input, output);
    output = ShadingDissolve(input, output);
    
    //output.color = gTexture.Sample(gSampler, input.texcoord);
   
    
    return output;
}