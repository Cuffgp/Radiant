struct VSInput {
    float3 Pos;
    float3 Normal;
    float2 UV;
};

struct VSOutput {
    float4 Position : SV_Position;
    float3 WorldPosition;
    float3 Normal;
    float2 UV;
};

struct ShaderData {
    float4x4 View;
    float4x4 Projection;
    float4 AmbientLight;
    float4 LightPosition;
    float4 LightColour;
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
    VSOutput output;

    float4x4 projection = pushData.Uniform.Projection;
    float4x4 view = pushData.Uniform.View;
    float4x4 transform = pushData.Transform;

    output.Position = mul(projection,mul(view, mul(transform, float4(input.Pos, 1.0))));
    output.WorldPosition = mul(transform, float4(input.Pos, 1.0)).xyz;
    output.UV = input.UV;
    output.Normal = input.Normal;
    
    return output;
}

[shader("fragment")]
float4 fragMain(uniform PushData pushData, VSOutput inVert) : SV_Target
{
    float3 norm = normalize(inVert.Normal);
    float3 lightDir = normalize(pushData.Uniform.LightPosition.xyz - inVert.WorldPosition);
    float diff = max(dot(norm, lightDir), 0.0);
    float3 diffuse = diff * pushData.Uniform.LightColour.xyz;

    float3 texColour = textures[NonUniformResourceIndex(pushData.TexIndex)].Sample(inVert.UV).xyz;
    float3 result = (pushData.Uniform.AmbientLight.xyz + diffuse) * texColour;

    return float4(result, 1.0);
}