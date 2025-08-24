//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

Texture2D txDiffuse[2]: register(t0);

SamplerState samLinear : register(s0);
SamplerState samNoWrap : register(s1);
//--------------------------------------------------------------------------------------
// Constant Buffer Variables
//--------------------------------------------------------------------------------------
cbuffer ConstantBuffer : register(b0)
{
    matrix World;
    matrix View;
    matrix Projection;
    float4 vLightDir;
    float4 vLightColor;
    float4 vOutputColor;
    float4 ambientColor;
    float4 param1;
    float4 param2;
    float4 param3;
    float3 cameraPosition;
    float time;
    float specularIntensity;
}


//--------------------------------------------------------------------------------------
struct VS_INPUT
{
    float4 Pos : POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
    float3 Tangent : TANGENT;
    float3 Binormal : BINORMAL;
};


struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
};


//--------------------------------------------------------------------------------------
// Vertex Shader
//--------------------------------------------------------------------------------------
PS_INPUT VS( VS_INPUT input )
{
    PS_INPUT output = (PS_INPUT)0;
    output.Pos = input.Pos;
    output.Pos.w = 1.0f;
    output.Pos = mul(output.Pos, World);

    output.Pos = mul(output.Pos, View);
    output.Pos = mul(output.Pos, Projection);

    output.Norm = normalize(mul(input.Norm, World));
    output.Tex = input.Tex;

    return output;
}

//Simple diffuse

float4 PS(PS_INPUT input) : SV_Target
{

    float4 texColor = txDiffuse[0].Sample(samLinear, input.Tex);

    float lightIntensity = saturate(dot(input.Norm, -(float3)vLightDir));

    float4 color = saturate(ambientColor * (1.0f - lightIntensity) + vLightColor * lightIntensity);

    color = color * texColor;

    color.a = texColor.a;
    return color;
}

float4 PSAlpha(PS_INPUT input) : SV_Target
{

    float4 texColor = txDiffuse[0].Sample(samNoWrap, input.Tex);

    float lightIntensity = saturate(dot(input.Norm, -(float3)vLightDir));

    float4 color = saturate(ambientColor * (1.0f - lightIntensity) + vLightColor * lightIntensity);

    color = color * texColor;

    color.a = 0.5f;
    return color;
}


//Black with alpha

float4 PSBlack(PS_INPUT input) : SV_Target
{

    float4 texColor = txDiffuse[0].Sample(samNoWrap, input.Tex);

    float4 color = float4(0.0f,0.0f,0.0f,texColor.a);

    return color;
}
