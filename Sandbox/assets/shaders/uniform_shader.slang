struct VSInput {
    float2 Pos;
    float3 Colour;
};

struct VertexOutput {
    float4 sv_position : SV_Position;
    float3 color;
};

[shader("vertex")]
VertexOutput vertMain(uniform float4x4 push, VSInput input) 
{
    VertexOutput output;
    output.sv_position = mul(push,float4(input.Pos, 0.0, 1.0));
    output.color = input.Colour;
    return output;
}

[shader("fragment")]
float4 fragMain(VertexOutput inVert) : SV_Target
{
    float3 color = inVert.color;
    return float4(color, 1.0);
}