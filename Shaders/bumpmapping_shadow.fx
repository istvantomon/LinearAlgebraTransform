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
    matrix mLightViewProj;
    float4 ambientColor;
    float fShadow;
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
    float3 viewDirection : TEXCOORD1;
    float4 depthPos : TEXCOORD2;
    float3 worldPos : TEXCOORD3;
};


//--------------------------------------------------------------------------------------
// Vertex Shader
//--------------------------------------------------------------------------------------

//for shadowmap
PS_INPUT VSShadow(VS_INPUT input)
{
    PS_INPUT output = (PS_INPUT)0;
    output.Pos = input.Pos;

    output.Pos.w = 1.0f;
    output.Pos = mul(output.Pos, World);
    output.worldPos = (float3)output.Pos;
    output.viewDirection = cameraPosition - (float3)output.Pos;
    output.viewDirection = normalize(output.viewDirection);

    output.depthPos = mul(output.Pos, mLightViewProj);
   // output.depthPos = mul(output.depthPos, Projection);
    output.Pos = mul(output.Pos, View);
    output.Pos = mul(output.Pos, Projection);

    output.Norm = mul(input.Norm, World);
    output.Tangent = mul(input.Tangent, World);
    output.Binormal = mul(input.Binormal, World);
    output.Tex = input.Tex;

    return output;
}



//Pixel shader

float4 PSShadow(PS_INPUT input) : SV_Target
{

    float4 texColor = txDiffuse[0].Sample(samLinear, input.Tex);

    float4 normalColor = txDiffuse[1].Sample(samLinear, input.Tex);
    normalColor = 2.0f * normalColor - 1.0f;

    //Calculate normal

    float3 nc = (normalColor.x * input.Tangent) + (normalColor.y * input.Binormal) + (normalColor.z * input.Norm);

    nc = normalize(nc);

    //Calculate position on shadowmap

    float2 lightTex;
    lightTex.x = 0.5*input.depthPos.x/input.depthPos.w+0.5f ;
    lightTex.y = -0.5*input.depthPos.y/input.depthPos.w+0.5f ;

    float4 depthColor = txDiffuse[2].Sample(samNoWrap, lightTex);
    float fdepth = depthColor.r * 128.0f + depthColor.g;


    // Calculate the amount of light on this pixel based on the bump map normal value.
    float lightIntensity = saturate(dot(nc, -(float3)vLightDir));

    // Determine the final diffuse color based on the diffuse color and the amount of light intensity.
    float4 color = saturate(ambientColor * (1.0f - lightIntensity)+vLightColor * lightIntensity);

    // Combine the final bump light color with the texture color.
    color = color * texColor;

    if (lightIntensity > 0)
    {

        // Calculate the reflection vector based on the light intensity, normal vector, and light direction.
        float3 reflection = normalize(2 * lightIntensity * (float3)nc + (float3)vLightDir);

        // Determine the amount of specular light based on the reflection vector, viewing direction, and specular power.
        float specular = pow(saturate(dot(reflection, input.viewDirection)), 16.0f);
        //     Now that we have the amount of specular light at this pixel we then multiply it by the specular intensity from the specular map to get a final value.

       // Use the specular map to determine the intensity of specular light at this pixel.

        specular = specular * specularIntensity;
      

       // Add the specular component last to the output color.
       // color.a = 100.0f * (texColor.r + texColor.g + texColor.b);
        color = saturate(color + vLightColor*specular);
    }
   

    //add shadow
    if (input.depthPos.z-0.001f > fdepth)
    {
        color = color * fShadow;
    }
    color.a = 1;
    return color;
}
