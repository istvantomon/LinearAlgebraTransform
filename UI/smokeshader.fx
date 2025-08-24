//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

Texture2D tx[3]: register(t0);

SamplerState samWrap : register(s0);
SamplerState samLinear : register(s1);
//--------------------------------------------------------------------------------------
// Constant Buffer Variables
//--------------------------------------------------------------------------------------
cbuffer ConstantBuffer : register(b0)
{
    matrix World;
    float4 vcolor;
    bool btransparent;
    float fsharpness;
    float ftransparency;
    float ftime;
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
    float2 Texcoords1 : TEXCOORD1;
    float2 Texcoords2 : TEXCOORD2;
    float2 Texcoords3 : TEXCOORD3;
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
    output.Tex = input.Tex;

    float2 v = input.Pos.xy;

    float3 scales = float3(1.0f, 2.0f, 3.0f);
    float3 scrollspeed = float3(0.06f, 0.105f, 0.12f);
    output.Texcoords1.x = cos(scrollspeed.x * ftime) * v.x * scales.x + sin(scrollspeed.x * ftime) * v.y * scales.x;
    output.Texcoords1.y = sin(scrollspeed.x * ftime) * v.x * scales.x - cos(scrollspeed.x * ftime) * v.y * scales.x;
    output.Texcoords2.x = cos(scrollspeed.y * ftime) * v.x * scales.y + sin(scrollspeed.y * ftime) * v.y * scales.y;
    output.Texcoords2.y = sin(scrollspeed.y * ftime) * v.x * scales.y - cos(scrollspeed.y * ftime) * v.y * scales.y;
    output.Texcoords3.x = cos(scrollspeed.z * ftime) * v.x * scales.z + sin(scrollspeed.z * ftime) * v.y * scales.z;
    output.Texcoords3.y = sin(scrollspeed.z * ftime) * v.x * scales.z - cos(scrollspeed.z * ftime) * v.y * scales.z;

    return output;
}

PS_INPUT VSTexDistortion(VS_INPUT input)
{
    PS_INPUT output = (PS_INPUT)0;
    output.Pos = input.Pos;
    output.Pos.w = 1.0f;
    output.Pos = mul(output.Pos, World);
    output.Tex = input.Tex;

    float3 scales = float3(1.0f, 2.0f, 3.0f);
    float3 scrollspeed = float3(0.06f, 0.105f, 0.12f);
    output.Texcoords1.x = cos(scrollspeed.x * ftime) * input.Tex.x * scales.x + sin(scrollspeed.x * ftime) * input.Tex.y * scales.x;
    output.Texcoords1.y = sin(scrollspeed.x * ftime) * input.Tex.x * scales.x - cos(scrollspeed.x * ftime) * input.Tex.y * scales.x;
    output.Texcoords2.x = cos(scrollspeed.y * ftime) * input.Tex.x * scales.y + sin(scrollspeed.y * ftime) * input.Tex.y * scales.y;
    output.Texcoords2.y = sin(scrollspeed.y * ftime) * input.Tex.x * scales.y - cos(scrollspeed.y * ftime) * input.Tex.y * scales.y;
    output.Texcoords3.x = cos(scrollspeed.z * ftime) * input.Tex.x * scales.z + sin(scrollspeed.z * ftime) * input.Tex.y * scales.z;
    output.Texcoords3.y = sin(scrollspeed.z * ftime) * input.Tex.x * scales.z - cos(scrollspeed.z * ftime) * input.Tex.y * scales.z;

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
    float distortionScale = 0.6;
    float distortionBias = 0.3;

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
    fireColor = vcolor*tx[1].Sample(samLinear, noiseCoords.xy);

    // Sample the alpha value from the alpha texture using the perturbed and distorted texture sampling coordinates.
    // This will be used for transparency of the fire.
    // Use the clamping sample state instead of the wrap sample state to prevent flames wrapping around.
    alphaColor = tx[0].Sample(samLinear, noiseCoords.xy);
    //Combine the alpha and the fire color to create the transparent blended final fire effect.

    // Set the alpha blending of the fire to the perturbed and distored alpha texture value.
    fireColor.a = alphaColor;

    return fireColor;
}