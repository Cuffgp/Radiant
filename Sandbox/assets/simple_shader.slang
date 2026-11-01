struct VSInput {
    float2 Pos;
    float3 Colour;
};

struct VertexOutput {
    float4 sv_position : SV_Position;
    float3 color;
};

struct ShaderData {
    float4x4 View;
    float4x4 Projection;
    float4x4 Transform;
}

[shader("vertex")]
VertexOutput vertMain(uniform ShaderData *shaderData, VSInput input) 
{
    VertexOutput output;
    float4x4 a = mul(shaderData.Projection,mul(shaderData.View, shaderData.Transform));
    output.sv_position = mul(a,float4(input.Pos, 0.0, 1.0));
    output.color = input.Colour;
    return output;
}

[shader("fragment")]
float4 fragMain(VertexOutput inVert) : SV_Target
{
    float3 color = inVert.color;
    return float4(color, 1.0);
}