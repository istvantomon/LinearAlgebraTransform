//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------
Texture2D tx[3]: register(t0);

//tx[0] is the shape
//tx[1] is the color
//tx[2] is the noise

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
    float time;
    float distortionScale;
    float distortionBias;
}


//--------------------------------------------------------------------------------------
struct VS_INPUT
{
    float4 Pos : POSITION;
    float2 Tex : TEXCOORD0;
    row_major float4x4 instWorld : INSTANCEWORLD;
    float4 instColor : INSTANCECOLOR;
};


struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float2 Tex : TEXCOORD0;
    float2 Texcoords1 : TEXCOORD1;
    float2 Texcoords2 : TEXCOORD2;
    float2 Texcoords3 : TEXCOORD3;
    float4 instColor : TEXCOORD4;
};


//--------------------------------------------------------------------------------------
// Vertex Shader
//--------------------------------------------------------------------------------------
PS_INPUT VS( VS_INPUT input )
{
    PS_INPUT output = (PS_INPUT)0;
    matrix rWorld = mul(input.instWorld, World);
    output.Pos = input.Pos;
    output.Pos = mul(output.Pos, rWorld);
    output.Pos = mul(output.Pos, View);
    output.Pos = mul(output.Pos, Projection);

    output.Tex = input.Tex;

    output.instColor = input.instColor;


    float3 scales = float3(1.0f, 2.0f, 3.0f);
    float3 scrollspeed = float3(0.2f, 0.35f, 0.4f);
    output.Texcoords1 = input.Tex * scales.x;
    output.Texcoords1.y = output.Texcoords1.y + (time * scrollspeed.x+input.Pos.x);
    output.Texcoords2 = (input.Tex * scales.y);
    output.Texcoords2.y = output.Texcoords2.y + (time * scrollspeed.y+input.Pos.y);
    output.Texcoords3 = (input.Tex * scales.z);
    output.Texcoords3.y = output.Texcoords3.y + (time * scrollspeed.z+input.Pos.z);

    
    return output;
}

PS_INPUT VSSmoke( VS_INPUT input )
{
    PS_INPUT output = (PS_INPUT)0;
    matrix rWorld = mul(input.instWorld, World);
    output.Pos = input.Pos;
    output.Pos = mul(output.Pos, rWorld);
    output.Pos = mul(output.Pos, View);
    output.Pos = mul(output.Pos, Projection);

    output.Tex = input.Tex;

    output.instColor = input.instColor;


    float3 scales = float3(1.0f, 2.0f, 3.0f);
    float3 scrollspeed = float3(0.06f, 0.105f, 0.12f);
    output.Texcoords1.x = cos(scrollspeed.x*time)*input.Tex.x * scales.x+ sin(scrollspeed.x *time) * input.Tex.y * scales.x;
    output.Texcoords1.y = sin(scrollspeed.x *time) * input.Tex.x * scales.x - cos(scrollspeed.x *time) * input.Tex.y * scales.x;
    output.Texcoords2.x = cos(scrollspeed.y * time) * input.Tex.x * scales.y + sin(scrollspeed.y * time) * input.Tex.y * scales.y;
    output.Texcoords2.y = sin(scrollspeed.y * time) * input.Tex.x * scales.y - cos(scrollspeed.y * time) * input.Tex.y * scales.y;
    output.Texcoords3.x = cos(scrollspeed.z * time) * input.Tex.x * scales.z + sin(scrollspeed.z * time) * input.Tex.y * scales.z;
    output.Texcoords3.y = sin(scrollspeed.z * time) * input.Tex.x * scales.z - cos(scrollspeed.z * time) * input.Tex.y * scales.z;

    
    return output;
}

//--------------------------------------------------------------------------------------
// Pixel Shader
//--------------------------------------------------------------------------------------
float4 PS(PS_INPUT input) : SV_Target
{
    float4 noise1;
    float4 noise2;
    float4 noise3;
    float4 finalNoise;
    float perturb;
    float2 noiseCoords;
    float4 fireColor;
    float4 alphaColor;
    float2 distortion1 = float2(0.1f, 0.2f);
    float2 distortion2 = float2(0.1f, 0.3f);
    float2 distortion3 = float2(0.1f, 0.1f);

    // Sample the same noise texture using the three different texture coordinates to get three different noise scales.
    noise1 = tx[2].Sample(samLinear, input.Texcoords1);
    noise2 = tx[2].Sample(samLinear, input.Texcoords2);
    noise3 = tx[2].Sample(samLinear, input.Texcoords3);

    // Move the noise from the (0, 1) range to the (-1, +1) range.
    noise1 = (noise1 - 0.5f) * 2.0f;
    noise2 = (noise2 - 0.5f) * 2.0f;
    noise3 = (noise3 - 0.5f) * 2.0f;

    // Distort the three noise x and y coordinates by the three different distortion x and y values.
    noise1.xy = noise1.xy * distortion1.xy;
    noise2.xy = noise2.xy * distortion2.xy;
    noise3.xy = noise3.xy * distortion3.xy;

    // Combine all three distorted noise results into a single noise result.
    finalNoise = noise1 + noise2 + noise3;

    // Perturb the input texture Y coordinates by the distortion scale and bias values.
    // The perturbation gets stronger as you move up the texture which creates the flame flickering at the top effect.
    perturb = ((1.0f - input.Tex.y) * distortionScale) + distortionBias;

    // Now create the perturbed and distorted texture sampling coordinates that will be used to sample the fire color texture.
    noiseCoords.xy = (finalNoise.xy * perturb) + input.Tex.xy;

    // Sample the color from the fire texture using the perturbed and distorted texture sampling coordinates.
    // Use the clamping sample state instead of the wrap sample state to prevent flames wrapping around.
    fireColor = tx[1].Sample(samNoWrap, noiseCoords.xy);

    // Sample the alpha value from the alpha texture using the perturbed and distorted texture sampling coordinates.
    // This will be used for transparency of the fire.
    // Use the clamping sample state instead of the wrap sample state to prevent flames wrapping around.
    alphaColor = tx[0].Sample(samNoWrap, noiseCoords.xy);
//Combine the alpha and the fire color to create the transparent blended final fire effect.

// Set the alpha blending of the fire to the perturbed and distored alpha texture value.
    fireColor.a = alphaColor;

    return fireColor*input.instColor;

   // return float4(0, 0, 0, 0);
}
