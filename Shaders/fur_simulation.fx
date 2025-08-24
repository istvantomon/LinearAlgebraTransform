//--------------------------------------------------------------------------------------
// 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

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
}

cbuffer ConstantBuffer2 : register(b1)
{
    matrix prevWorld;
    float deltaTime;
}


//--------------------------------------------------------------------------------------
struct VS_INPUT
{
    float4 Pos : POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
    float3 pData : TANGENT;
    float3 pColor : BINORMAL;
};


struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
    float3 Color : TEXCOORD1;
    float3 worldPos : TEXCOORD2;
    float3 prevPos : TEXCOORD3;
};


//--------------------------------------------------------------------------------------
// Vertex Shader
//--------------------------------------------------------------------------------------
PS_INPUT VS( VS_INPUT input )
{
    PS_INPUT output = (PS_INPUT)0;

    output.Pos = mul(input.Pos, World); 
    output.Norm = mul(input.Norm, World);
    output.Tex = input.Tex;
    output.prevPos = mul(input.Pos, prevWorld);
    output.Color = input.pColor;

    return output;
}

//Geometry shader

[maxvertexcount(6)]
void GS(point PS_INPUT input[1], inout LineStream<PS_INPUT> OutputStream)
{
    float size = input[0].Tex.x;
    float softness = input[0].Tex.y;

    float3 vert[6];
    float3 norm[6];

    vert[0] = input[0].Pos.xyz;
    for (int i = 1; i < 6; i++)
    {
        norm[i] = i * float3(0.0f, -softness, 0.0f)/5.0f+(5.0f-i)*i*input[0].Norm/5.0f ;
      //  norm[i]= i*float3(0.0f,sin(5.0f*time+5.0f*input[0].Pos.x)*softness,0.0f)/5.0f+ (5.0f - i) * i * input[0].Norm / 5.0f;
        norm[i] = normalize(norm[i]);
        vert[i] = vert[i - 1] + (size/5.0f) * norm[i];
    }
    norm[0] = norm[1];

 
   
    // Now we "append" or add the vertices to the outgoing stream list
    PS_INPUT outputVert=(PS_INPUT)0;
    for (int i = 0; i < 6; i++)
    {
        outputVert.worldPos = vert[i];
        outputVert.Pos = mul(float4(vert[i], 1.0f),View);
        outputVert.Pos = mul(outputVert.Pos, Projection);
        outputVert.Tex = float2(0.0f,0.0f);
        outputVert.Norm = norm[i];
        outputVert.Color = input[0].Color;
        OutputStream.Append(outputVert);
    }
}


float4 PS(PS_INPUT input) : SV_Target
{
    
    float3 v = cameraPosition - input.worldPos;
    float3 w = v - dot(v, input.Norm) * input.Norm;
    w = normalize(w);
    float s = dot(normalize(vLightDir), w);
    float3 color = max(0.0f,-s*vLightColor * input.Color);

    float spec = pow(-s, 16.0f);
    color += spec*specularIntensity ;
    return float4(color,1.0f);
}
