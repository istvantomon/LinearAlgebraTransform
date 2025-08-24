//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

Texture2D tx[2]: register(t0);

SamplerState samLinear : register(s0);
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
}


//--------------------------------------------------------------------------------------
struct VS_INPUT
{
    float4 Pos : POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
    float3 Tangent : TANGENT;
    float3 Binormal : BINORMAL;
    row_major float4x4 instWorld : INSTANCEWORLD;
    float4 instcolor : INSTANCECOLOR;
};


struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
    float3 Tangent : TANGENT;
    float3 Binormal : BINORMAL;
    float3 viewDirection : TEXCOORD1;
};


//--------------------------------------------------------------------------------------
// Vertex Shader
//--------------------------------------------------------------------------------------
PS_INPUT VS( VS_INPUT input )
{
    PS_INPUT output = (PS_INPUT)0;
    matrix rWorld = mul(input.instWorld, World);
    output.Pos = input.Pos;
    output.Pos = mul( output.Pos, rWorld );
    output.viewDirection = cameraPosition - (float3)output.Pos;
    output.viewDirection = normalize(output.viewDirection);

    output.Pos = mul( output.Pos, View );
    output.Pos = mul( output.Pos, Projection );

    output.Norm = mul( input.Norm, rWorld );
    output.Tangent = mul(input.Tangent, rWorld);
    output.Binormal = mul(input.Binormal, rWorld);
    output.Tex = input.Tex;
    
    return output;
}


//--------------------------------------------------------------------------------------
// Pixel Shader
//--------------------------------------------------------------------------------------
float4 PS(PS_INPUT input) : SV_Target
{
    //Refraction 

   // float4 texColor = txDiffuse[0].Sample(samLinear, input.Tex);

    float4 normalColor = tx[1].Sample(samLinear, input.Tex);
    normalColor = 2.0f * normalColor - 1.0f;

    //Create illusion of waves by mixing water normal map

    float3 nc = (normalColor.x * input.Tangent) + (normalColor.y * input.Binormal) + (normalColor.z * input.Norm);

    nc = normalize(nc);


    // Calculate the amount of light on this pixel based on the bump map normal value.
    float lightIntensity = saturate(dot(nc, -(float3)vLightDir));


    float4 color = 0;

    if (lightIntensity > 0)
    {
      color = vLightColor*tx[0].Sample(samLinear,float2(lightIntensity,0.5f));
    }
    color.a = 1;
    return color ;
}
