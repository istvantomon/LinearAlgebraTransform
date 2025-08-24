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
cbuffer ConstantBuffer : register( b0 )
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
    row_major float4x4 instWorld : INSTANCEWORLD;
    float4 instColor : INSTANCECOLOR;
};


struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
    float4 depthPos : TEXCOORD2;
    float3 worldPos : TEXCOORD3;
    float4 instColor : TEXCOORD4;
};


//--------------------------------------------------------------------------------------
// Vertex Shader
//--------------------------------------------------------------------------------------

PS_INPUT VS(VS_INPUT input)
{
    PS_INPUT output = (PS_INPUT)0;
    matrix rWorld = mul(input.instWorld, World);
    matrix rWorldViewProj = mul(input.instWorld, WorldViewProj);
    output.Pos = mul(input.Pos,rWorldViewProj);

    output.Norm = normalize(mul(input.Norm, rWorld));
    output.Tex = input.Tex;

    output.instColor = input.instColor;
    return output;
}

PS_INPUT VSFoliage(VS_INPUT input)
{
    PS_INPUT output = (PS_INPUT) 0;
    matrix rWorldViewProj = mul(input.instWorld, WorldViewProj);
    output.Pos = mul(input.Pos, rWorldViewProj);

    output.Norm = input.Norm;
    output.Tex = input.Tex;

    output.instColor = input.instColor;
    return output;
}


//--------------------------------------------------------------------------------------
// Pixel Shader
//--------------------------------------------------------------------------------------
float4 PS(PS_INPUT input) : SV_Target
{
      float4 texColor = txDiffuse[0].Sample(samNoWrap, input.Tex) *input.instColor;
      float lightIntensity = dot(input.Norm, -(float3)vLightDir);
      float4 color = ambientColor * (1.0f - lightIntensity) + vLightColor * lightIntensity;
      color = color * texColor;
      color.a = texColor.a* input.instColor.a;
      return color;
}

float4 PSFoliage(PS_INPUT input) : SV_Target
{
    float4 texColor = txDiffuse[0].Sample(samLinear, input.Tex) * input.instColor;
    if (texColor.a < 0.5)
        discard;
    float lightIntensity = dot(input.Norm, -(float3) vLightDir);
    float4 color = ambientColor * (1.0f - lightIntensity) + vLightColor * lightIntensity;
    color = color * texColor*float4(input.Norm, 1.0);;
    color.a = texColor.a ;
    return color;
}