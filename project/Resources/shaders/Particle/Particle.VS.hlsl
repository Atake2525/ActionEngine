#include "Particle.hlsli"

struct ParticleForGPU {
    row_major float4x4 wvp;
    float4 color;
};
StructuredBuffer<ParticleForGPU> gParticle : register(t0);

struct VertexShaderInput {
    float4 position : POSITION0;
    float2 texcoord : TEXCOORD0;
};

VertexShaderOutput main(VertexShaderInput input, uint instanceId : SV_InstanceID) {
    VertexShaderOutput output;
    output.position = mul(input.position, gParticle[instanceId].wvp);
    output.texcoord = input.texcoord;
    output.color = gParticle[instanceId].color;
    return output;
}
