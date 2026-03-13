cbuffer constants : register(b0)
{
    float3 Offset;
    float Radius;
    float4 FixedColor;
}

// ShaderW0.hlsl
struct VS_INPUT
{
    float4 position : POSITION; // Input position from vertex buffer
    float4 color : COLOR; // Input color from vertex buffer
};

struct PS_INPUT
{
    float4 position : SV_POSITION; // Transformed position to pass to the pixel shader
    float4 color : COLOR; // Color to pass to the pixel shader
};

PS_INPUT mainVS(VS_INPUT input)
{
    PS_INPUT output;
    input.position.xyz *= Radius;
    output.position = float4(Offset, 0) + input.position;
    // ���� �ٸ� Type Ball ������ ����
    output.color = input.color * FixedColor;
    
    return output;
}

float4 mainPS(PS_INPUT input) : SV_TARGET
{
    // Output the color directly
    return input.color;
}