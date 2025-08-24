//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

Texture2D txDiffuse[1] : register(t0);

SamplerState samLinear : register(s0);
SamplerState samNoWrap : register(s1);
//--------------------------------------------------------------------------------------
// Constant Buffer Variables
//--------------------------------------------------------------------------------------
cbuffer ConstantBuffer : register(b0)
{
    matrix World;
    matrix WorldViewProj;
    float4 vLightDir;
    float4 vLightColor;
    float4 ambientColor;
    float time;
}


//--------------------------------------------------------------------------------------
struct VS_INPUT
{
    float4 Pos : POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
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

PS_INPUT VS(VS_INPUT input)
{
    PS_INPUT output = (PS_INPUT) 0;
    output.Pos = mul(input.Pos, WorldViewProj);
    output.Norm = normalize(mul(input.Norm, World));
    output.Tex = input.Tex;
    return output;
}

PS_INPUT VSFoliage(VS_INPUT input)
{
    PS_INPUT output = (PS_INPUT) 0;
    output.Pos = mul(input.Pos, WorldViewProj);
    output.Norm = input.Norm;
    output.Tex = input.Tex;
    return output;
}


//--------------------------------------------------------------------------------------
// Pixel Shader
//--------------------------------------------------------------------------------------
float4 PS(PS_INPUT input) : SV_Target
{
    float4 texColor = txDiffuse[0].Sample(samLinear, input.Tex) ;
    float lightIntensity = saturate(dot(input.Norm, -(float3) vLightDir));
    float4 color = ambientColor * (1.0f - lightIntensity) + vLightColor * lightIntensity;
    color = color * texColor;
    color.a = texColor.a ;
    return color;
}

float4 PSMask(PS_INPUT input) :SV_Target
{
    float x = txDiffuse[0].Sample(samLinear, input.Tex).r;
    return float4(x, x, x, 1.0);
}

float4 PSFoliage(PS_INPUT input) : SV_Target
{
    float4 texColor = txDiffuse[0].Sample(samLinear, input.Tex) ;
    if (texColor.a < 0.5)
        discard;
    float lightIntensity = -vLightDir.y;
    float4 color = ambientColor * (1.0f - lightIntensity) + vLightColor * lightIntensity;
    color = color * texColor * float4(input.Norm, 1.0);
    color.a = texColor.a;
    return color;
   
}