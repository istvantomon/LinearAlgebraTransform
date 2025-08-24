//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

Texture2D tx: register(t0);

SamplerState samLinear : register(s1);
//--------------------------------------------------------------------------------------
// Constant Buffer Variables
//--------------------------------------------------------------------------------------
cbuffer ConstantBuffer : register(b0)
{
    matrix World;
    float2 texel;
    float4 vColor;
}


//--------------------------------------------------------------------------------------
struct VS_INPUT
{
    float4 Pos : POSITION;
    float2 Tex : TEXCOORD0;
};


//--------------------------------------------------------------------------------------


struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float2 Tex : TEXCOORD0;
};


//--------------------------------------------------------------------------------------
// Vertex Shader
//--------------------------------------------------------------------------------------
PS_INPUT VS( VS_INPUT input )
{
    PS_INPUT output = (PS_INPUT)0;
    output.Pos = input.Pos; 
    output.Pos.w = 1;
    output.Pos = mul( output.Pos, World );

    output.Tex = input.Tex;
    
    return output;
}


//--------------------------------------------------------------------------------------
// Pixel Shader
//--------------------------------------------------------------------------------------
float4 PS(PS_INPUT input) : SV_Target
{
    float4 color = tx.Sample(samLinear,input.Tex);
    color.a = 1.0f;
    return color;
}

float4 PSVerticalBlur(PS_INPUT input) : SV_Target
{
    float4 color = 0.0f;
    
    for (int i = -4; i <= 4; i++)
    {
        float2 tex = input.Tex;
        tex.x += i * texel.x;
        color += tx.Sample(samLinear, tex);
    }

    color = color / 9.0f;
    color.a = 1;
    return color;
}


float4 PSHorizontalBlur(PS_INPUT input) : SV_Target
{
    float4 color = 0.0f;
    for (int i = -4; i <= 4; i++)
    {
        float2 tex = input.Tex;
        tex.y += i * texel.y;
        color += tx.Sample(samLinear, tex);
    }

    color = color / 9.0f;
    color.a = 1;
    return color;
 }