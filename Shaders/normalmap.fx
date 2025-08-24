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
	matrix View;
	matrix Projection;
	float4 vLightDir;
	float4 vLightColor;
	float4 vOutputColor;
    float time;
    float3 cameraPosition;
    float specularIntensity;
    matrix mLightView;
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
    float3 Tangent : TANGENT;
    float3 Binormal : BINORMAL;
};


//--------------------------------------------------------------------------------------
// Vertex Shader
//--------------------------------------------------------------------------------------
PS_INPUT VS( VS_INPUT input )
{
    PS_INPUT output = (PS_INPUT)0;
    output.Pos = input.Pos; 
    output.Pos = mul( output.Pos, World );
    output.Pos = mul( output.Pos, View );
    output.Pos = mul( output.Pos, Projection );

    output.Norm = mul( input.Norm, World );
    output.Tangent = mul(input.Tangent, World);
    output.Binormal = mul(input.Binormal, World);
    output.Tex = input.Tex;
    
    return output;
}

//--------------------------------------------------------------------------------------
// Pixel Shader
//--------------------------------------------------------------------------------------
float4 PS(PS_INPUT input) : SV_Target
{

    float4 normalColor = txDiffuse[1].Sample(samLinear, input.Tex);
    normalColor = 2.0f * normalColor - 1.0f;

    //Create illusion of waves by mixing water normal map

    float3 nc = (normalColor.x * input.Tangent) + (normalColor.y * input.Binormal) + (normalColor.z * input.Norm);
    nc = -normalize(nc);
    nc = (nc + 1.0f) / 2.0f;
    float4 color = float4(nc.r, nc.g, nc.b, 1.0f);

    return color ;
}
