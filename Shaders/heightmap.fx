//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------
Texture2D  tx : register(t0);
SamplerState samLinear : register(s1);
//--------------------------------------------------------------------------------------
// Constant Buffer Variables
//--------------------------------------------------------------------------------------
cbuffer ConstantBuffer : register(b0)
{
    matrix World;
    matrix ViewProj;
    matrix Projection;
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


//--------------------------------------------------------------------------------------


struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float2 Tex : TEXCOORD0;
    float4 depthPos : TEXCOORD1;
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
    output.Pos = mul(output.Pos, ViewProj);
    output.depthPos = output.Pos;
    
    output.Tex = input.Tex;
    return output;
}


//--------------------------------------------------------------------------------------
// Pixel Shader
//--------------------------------------------------------------------------------------
float4 PS(PS_INPUT input) : SV_Target
{
    float fdepth =input.depthPos.z ;
    float4 color =  0;
    int x = floor(fdepth / 128.0f);
    color.b = x / 128.0f;
    fdepth = fdepth - 128.0f * x;
    color.r = floor(fdepth) / 128.0f;
    color.g = fdepth - floor(fdepth);
    color.a = 1;
    return color;
}

float4 PSAlpha(PS_INPUT input) : SV_Target
{
    float4 texColor = tx.Sample(samLinear,input.Tex);
    float fdepth = input.depthPos.z;
    float4 color = 0;
    int x = floor(fdepth / 128.0f);
    color.b = x / 128.0f;
    fdepth = fdepth - 128.0f * x;
    color.r = floor(fdepth) / 128.0f;
    color.g = fdepth - floor(fdepth);

    color.a = texColor.a;
    return color;
}