//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

Texture2D tx[4]: register(t0);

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
    float3 Tangent : TANGENT;
    float3 Binormal : BINORMAL;
};


struct HS_INPUT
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
    float3 ViewDirection : TEXCOORD1;
    float4 depthPos : TEXCOORD2;
    float3 worldPos : TEXCOORD3;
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
    output.Tangent = input.Tangent;
    output.Binormal = input.Binormal;

    return output;
}

//Simple diffuse

float4 PSShadow(PS_INPUT input) : SV_Target
{

    float4 texColor = tx[0].Sample(samLinear, input.Tex);

    float lightIntensity = saturate(dot(input.Norm, -(float3)vLightDir));

    float4 color = saturate(ambientColor * (1.0f - lightIntensity) + vLightColor * lightIntensity);
    color = color * texColor;

    //Calculate position on shadowmap

    float2 lightTex;
    lightTex.x = 0.5 * input.depthPos.x / input.depthPos.w + 0.5f;
    lightTex.y = -0.5 * input.depthPos.y / input.depthPos.w + 0.5f;

    float4 depthColor = tx[3].Sample(samNoWrap, lightTex);
    float fdepth = depthColor.r * 128.0f + depthColor.g + depthColor.b*(float)(1<<14);

    if (lightIntensity > 0)
    {

            // Calculate the reflection vector based on the light intensity, normal vector, and light direction.
        float3 reflection = normalize(2 * lightIntensity * input.Norm + (float3)vLightDir);

        // Determine the amount of specular light based on the reflection vector, viewing direction, and specular power.
        float specular = pow(saturate(dot(reflection, input.ViewDirection)), 16.0f);
        //     Now that we have the amount of specular light at this pixel we then multiply it by the specular intensity from the specular map to get a final value.

        specular = specular * specularIntensity;

        // Add the specular component last to the output color.
        color = saturate(color + specular * vLightColor);
    }

    //add shadow
    if (input.depthPos.z - 0.001f > fdepth && lightTex.x<1.0f && lightTex.x>0.0f && lightTex.y<1.0f && lightTex.y>0.0f)
    {
        color = color * fShadow;
    }

    color.a = texColor.a;

    return color;
}

float4 PS(PS_INPUT input) : SV_Target
{

    float4 texColor = tx[0].Sample(samLinear, input.Tex);

    float4 normalColor = tx[2].Sample(samLinear, input.Tex);
    normalColor = 2.0f * normalColor - 1.0f;
    float3 arbitrary = float3(0.0f, 1.0f, 0.0f);

    float3 tangent = normalize(cross(input.Norm, arbitrary));
    float3 binormal = normalize(cross(input.Norm, tangent));
    float3 nc= (normalColor.x * tangent) + (normalColor.y * binormal) + (normalColor.z * input.Norm);

    float lightIntensity = saturate(dot(nc, -(float3)vLightDir));

    float4 color = saturate(ambientColor * (1.0f - lightIntensity) + vLightColor * lightIntensity);
    color = color * texColor;

    if (lightIntensity > 0)
    {

        // Calculate the reflection vector based on the light intensity, normal vector, and light direction.
    float3 reflection = normalize(2 * lightIntensity * nc + (float3)vLightDir);

    // Determine the amount of specular light based on the reflection vector, viewing direction, and specular power.
    float specular = pow(saturate(dot(reflection, input.ViewDirection)), 16.0f);
    //     Now that we have the amount of specular light at this pixel we then multiply it by the specular intensity from the specular map to get a final value.

    specular = specular * specularIntensity;

    // Add the specular component last to the output color.
    color = saturate(color + specular * vLightColor);
    }

    color.a = texColor.a;

    return color;
}