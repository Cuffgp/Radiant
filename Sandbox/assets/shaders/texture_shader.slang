struct VSInput {
    float2 Pos;
    float2 UV;
};

struct VSOutput {
    float4 sv_position : SV_Position;
    float2 UV;
};

struct ShaderData {
    float4x4 View;
    float4x4 Projection;
    float4x4 Transform;
};

struct PushData {
    float4x4 Transform;
    ShaderData* Uniform;
    uint32_t TexIndex;
};

Sampler2D textures[];

[shader("vertex")]
VSOutput vertMain(uniform PushData pushData, VSInput input) 
{
    float4x4 projection = pushData.Uniform.Projection;
    float4x4 view = pushData.Uniform.View;
    VSOutput output;
    float4x4 a = mul(projection,mul(view, pushData.Transform));
    output.sv_position = mul(a,float4(input.Pos, 0.0, 1.0));
    output.UV = input.UV;
    return output;
}

[shader("fragment")]
float4 fragMain(uniform PushData pushData, VSOutput inVert) : SV_Target
{
    float3 color = textures[NonUniformResourceIndex(pushData.TexIndex)].Sample(inVert.UV).rgb;
    return float4(color, 1.0);
}