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
    float4 ambientColor;
    float4 param1;
    float4 param2;
    float4 param3;
    float3 cameraPosition;
    float time;
    float startTime;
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
    float2 Tex : TEXCOORD0;
    float4 Color : TEXCOORD1;
    float4 worldPos : TEXCOORD2;
};



//--------------------------------------------------------------------------------------
// Vertex Shader
//--------------------------------------------------------------------------------------
PS_INPUT VS( VS_INPUT input )
{
    PS_INPUT output = (PS_INPUT)0;
    float4 vn = float4(input.Norm.x, input.Norm.y, input.Norm.z, 0.0f);
    float t = (time - startTime) / input.pData.y + input.pData.z;;
    t = t - floor(t);
    output.Pos = input.Pos+vn*t*input.pData.y*input.pData.x;
    output.Pos.w = 1.0f;
    output.Pos = mul(output.Pos, World); 
    output.worldPos = output.Pos;

    output.Tex = input.Tex;
    output.Color.r = input.pColor.x ;
    output.Color.g = input.pColor.y;
    output.Color.b = input.pColor.z;

    //decay
    output.Color.a =pow(1.0f-t,0.1);

    return output;
}

//Geometry shader

[maxvertexcount(4)]
void GS(point PS_INPUT input[1], inout TriangleStream<PS_INPUT> OutputStream)
{
    float size = input[0].Tex.x;
    // The point passed in is in the horizontal center of the billboard, and at the bottom vertically. Because of this,
    // we will take the trees width and divide it by two when finding the x axis for the quads vertices.
    float halfWidth = size / 2.0f;

    // The billboard will only be rotated on the y axis, so it's up vector will always be 0,1,0. Because of this, we can
    // find the billboards vertices using the cameras position and the billboards position. We start by getting the billboards
    // plane normal:
    float3 planeNormal = input[0].worldPos.xyz - cameraPosition;
    planeNormal.y = 0.0f;
    planeNormal = normalize(planeNormal);

    float3 upVector = float3(0.0f, 1.0f, 0.0f);

    // Now we need to find the billboards right vector, so we can easily find the billboards vertices from the input point
    float3 rightVector = normalize(cross(planeNormal, upVector)); // Cross planes normal with the up vector (+y) to get billboards right vector

    rightVector = rightVector * halfWidth; // change the length of the right vector to be half the width of the billboard

    // Get the billboards "height" vector which will be used to find the top two vertices in the billboard quad
    upVector = float3(0, size, 0);

    // Create the billboards quad
    float3 vert[4];

    // We get the points by using the billboards right vector and the billboards height
    vert[0] = input[0].worldPos.xyz - rightVector; // Get bottom left vertex
    vert[1] = input[0].worldPos.xyz + rightVector; // Get bottom right vertex
    vert[2] = input[0].worldPos.xyz - rightVector + upVector; // Get top left vertex
    vert[3] = input[0].worldPos.xyz + rightVector + upVector; // Get top right vertex

    // Get billboards texture coordinates
    float2 texCoord[4];
    texCoord[0] = float2(0.0f, 1.0f);
    texCoord[1] = float2(1.0f, 1.0f);
    texCoord[2] = float2(1.0f, 0.0f);
    texCoord[3] = float2(0.0f, 0.0f);

    // Now we "append" or add the vertices to the outgoing stream list
    PS_INPUT outputVert;
    for (int i = 0; i < 4; i++)
    {
        outputVert.Pos = mul(float4(vert[i], 1.0f),View);
        outputVert.Pos = mul(outputVert.Pos, Projection);
        outputVert.worldPos = float4(vert[i], 0.0f);
        outputVert.Tex = texCoord[i];
        outputVert.Color = input[0].Color;
        OutputStream.Append(outputVert);
    }
}


float4 PS(PS_INPUT input) : SV_Target
{
  //  if (input.Tex.x * input.Tex.x + input.Tex.y * input.Tex.y > 1.0f)
  //      return 0;

    return input.Color;
}
