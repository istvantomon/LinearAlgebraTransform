//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

Texture2D txDiffuse[3]: register(t0);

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
    float4 ambientColor;
    float4 param1;
    float4 param2;
    float4 param3;
    float3 cameraPosition;
    float time;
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
    float4 instColor : INSTANCECOLOR;
};


struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
    float3 Tangent : TANGENT;
    float3 Binormal : BINORMAL;
    float3 viewDirection : TEXCOORD1;
    float4 depthPos : TEXCOORD2;
    float3 worldPos : TEXCOORD3;
    float4 instColor : INSTANCECOLOR;
};


PS_INPUT VS(VS_INPUT input)
{
    PS_INPUT output = (PS_INPUT)0;
    matrix rWorld = mul(input.instWorld, World);
    output.Pos = input.Pos;
    output.Pos = mul(output.Pos, rWorld);

    output.viewDirection = cameraPosition - (float3)output.Pos;
    output.viewDirection = normalize(output.viewDirection);

    output.Pos = mul(output.Pos, View);
    output.Pos = mul(output.Pos, Projection);

    output.Norm = mul(input.Norm, rWorld);
    output.Tangent = mul(input.Tangent, rWorld);
    output.Binormal = mul(input.Binormal, rWorld);
    output.Tex = input.Tex;

    output.instColor = input.instColor;
    return output;
}


float4 PS(PS_INPUT input) : SV_Target
{

    float4 texColor = txDiffuse[0].Sample(samLinear, input.Tex)*input.instColor;

    float4 normalColor = txDiffuse[1].Sample(samLinear, input.Tex);
    normalColor = 2.0f * normalColor - 1.0f;

    //Create illusion of waves by mixing water normal map

    float3 nc = (normalColor.x * input.Tangent) + (normalColor.y * input.Binormal) + (normalColor.z * input.Norm);

    nc = normalize(nc);


    // Calculate the amount of light on this pixel based on the bump map normal value.
    float lightIntensity = max(0,saturate(dot(nc, -(float3)vLightDir)));

    // Determine the final diffuse color based on the diffuse color and the amount of light intensity.
    float4 color = saturate(vLightColor * lightIntensity);

    // Combine the final bump light color with the texture color.
    color = color * texColor;


        // Calculate the reflection vector based on the light intensity, normal vector, and light direction.
    float3 reflection = normalize(2 * lightIntensity * (float3)nc + (float3)vLightDir);

    // Determine the amount of specular light based on the reflection vector, viewing direction, and specular power.
    float specular = pow(saturate(dot(reflection, input.viewDirection)), 16.0f);
    //     Now that we have the amount of specular light at this pixel we then multiply it by the specular intensity from the specular map to get a final value.

    // Use the specular map to determine the intensity of specular light at this pixel.
    specular = specular * specularIntensity;

    // Add the specular component last to the output color.
    // color.a = 100.0f * (texColor.r + texColor.g + texColor.b);
    color = saturate(color + specular * vLightColor);

    color.a = 1;
    return color;
}

float4 PSOnlySpecular(PS_INPUT input) : SV_Target
{

    float4 normalColor = txDiffuse[1].Sample(samLinear, input.Tex);
    normalColor = 2.0f * normalColor - 1.0f;

    //Create illusion of waves by mixing water normal map

    float3 nc = (normalColor.x * input.Tangent) + (normalColor.y * input.Binormal) + (normalColor.z * input.Norm);

    nc = normalize(nc);

    // Calculate the amount of light on this pixel based on the bump map normal value.
    float lightIntensity = max(0,saturate(dot(nc, -(float3)vLightDir)));

    // Calculate the reflection vector based on the light intensity, normal vector, and light direction.
    float3 reflection = normalize(2 * lightIntensity * (float3)nc + (float3)vLightDir);

    // Determine the amount of specular light based on the reflection vector, viewing direction, and specular power.
    float specular = pow(saturate(dot(reflection, input.viewDirection)), 16.0f);
    //     Now that we have the amount of specular light at this pixel we then multiply it by the specular intensity from the specular map to get a final value.

    specular = specular * specularIntensity;

       // Add the specular component last to the output color.
       // color.a = 100.0f * (texColor.r + texColor.g + texColor.b);
     float4 color = specular * vLightColor;
     color.a = 1;
     return color;
}