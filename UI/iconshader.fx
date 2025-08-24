//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

Texture2D tx: register(t0);

SamplerState samWrap : register(s0);
SamplerState samLinear : register(s1);
//--------------------------------------------------------------------------------------
// Constant Buffer Variables
//--------------------------------------------------------------------------------------
cbuffer ConstantBuffer : register(b0)
{
    matrix World;
    float4 vcolor;
    float btransparent;
    float fsharpness;
    float ftransparency;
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
    float2 wPos : TEXCOORD1;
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
    output.wPos.x = input.Pos.x;
    output.wPos.y = input.Pos.y;
    
    return output;
}


//--------------------------------------------------------------------------------------
// Pixel Shader
//--------------------------------------------------------------------------------------
float4 PS(PS_INPUT input) : SV_Target
{
    float4 txColor = tx.Sample(samLinear,input.Tex) ;
    float4 color = vcolor * txColor;
    color.a = vcolor.a * (1.0f - btransparent * ((txColor.r + txColor.g + txColor.b < 0.1)));
    return color;
}

float4 PSUniColor(PS_INPUT input) : SV_Target
{
    return vcolor;
}

float4 PSPolygon(PS_INPUT input) : SV_Target
{
    float4 color=0.0f;
    if (input.Tex.x < 0.1f)
    {
        color=float4(0.0f, 0.0f, 0.0f, 1.0f);
    }
    else if (input.Tex.x > 0.9f)
    {
        color = tx.Sample(samWrap, input.wPos)*vcolor;
    }

    return color;
}

float4 PSColorPalette(PS_INPUT input) : SV_Target
{
    float4 color=float4(0.0f,0.0f,0.0f,1.0f);

    if (0.0f <= 3.0f*input.Tex.y && 3.0f * input.Tex.y < 1.0f)
    {
        color.r = 1.0f;
        color.g = input.Tex.x;
        color.b = input.Tex.y * 3.0f;
    }
    else if (1.0f <= 3.0f * input.Tex.y && 3.0f * input.Tex.y < 2.0f)
    {
        color.g = 1.0f;
        color.b = input.Tex.x;
        color.r = input.Tex.y * 3.0f-1.0f;
    }
    else
    {
        color.b = 1.0f;
        color.r = input.Tex.x;
        color.g = input.Tex.y * 3.0f-2.0f;
    }

    return color;
}