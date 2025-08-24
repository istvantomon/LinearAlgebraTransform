//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

Texture2D tx: register(t0);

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
    float time;
    float3 cameraPosition;
    float specularIntensity;
    matrix mLightView;
    float4 ambientColor;
    float fShadow;
}


//--------------------------------------------------------------------------------------
struct VS_INPUT
{
    float4 Pos : POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
};


struct HS_INPUT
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
HS_INPUT VS(VS_INPUT input)
{
    HS_INPUT output = (HS_INPUT)0;

    output.Pos = input.Pos;
    output.Norm = input.Norm;
    output.Tex = input.Tex;

    return output;
}

//Simple diffuse

float4 PS(PS_INPUT input) : SV_Target
{

      float4 texColor = tx.Sample(samNoWrap, input.Tex);

      float lightIntensity = saturate(dot(input.Norm, -(float3)vLightDir));

      float4 color = saturate(ambientColor * (1.0f - lightIntensity) + vLightColor * lightIntensity);

      color = color * texColor;

      color.a = texColor.a;

      return color;
}

float4 PSIridescence(PS_INPUT input) : SV_Target
{
     float3 nc = input.Norm ;


    // Calculate the amount of light on this pixel based on the bump map normal value.
    float lightIntensity = saturate(dot(nc, -(float3)vLightDir));


    float4 color = 0;

    if (lightIntensity > 0)
    {
      color = vLightColor * tx.Sample(samLinear,float2(lightIntensity,0.5f));
    }
    color.a = 1;
    return color;
}