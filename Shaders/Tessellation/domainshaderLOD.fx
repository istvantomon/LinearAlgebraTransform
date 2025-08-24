Texture2D tx[3]: register(t0);
SamplerState samLinear : register(s0);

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
    matrix mLightViewProj;
    float4 ambientColor;
    float fShadow;
    float fDisplacement;
}


//////////////
// TYPEDEFS //
//////////////

struct ConstantOutputType
{
    float edges[3] : SV_TessFactor;
    float inside : SV_InsideTessFactor;
};

struct HullOutputType
{
    float4 Pos : POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
    float3 Tangent : TANGENT;
    float3 Binormal : BINORMAL;
};

struct PixelInputType
{
    float4 Pos : SV_POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
    float3 ViewDirection : TEXCOORD1;
    float4 depthPos : TEXCOORD2;
    float3 worldPos : TEXCOORD3;
};

////////////////////////////////////////////////////////////////////////////////
// Domain Shader
////////////////////////////////////////////////////////////////////////////////
[domain("tri")]

PixelInputType DSShadow(ConstantOutputType input, float3 uvwCoord : SV_DomainLocation, const OutputPatch<HullOutputType, 3> patch)
{
    float3 vertexPosition;
    float3 vnormal;
    float3 normal;
    float3 tangent;
    float3 binormal;
    PixelInputType output = (PixelInputType)0;

    output.Tex = uvwCoord.x * patch[0].Tex + uvwCoord.y * patch[1].Tex + uvwCoord.z * patch[2].Tex;
    tangent= uvwCoord.x * patch[0].Tangent + uvwCoord.y * patch[1].Tangent + uvwCoord.z * patch[2].Tangent;
    binormal= uvwCoord.x* patch[0].Binormal + uvwCoord.y * patch[1].Binormal + uvwCoord.z * patch[2].Binormal;
    normal= uvwCoord.x * patch[0].Norm + uvwCoord.y * patch[1].Norm + uvwCoord.z * patch[2].Norm;
 
    float4 h = tx[1].SampleLevel(samLinear, output.Tex, 0);
    h = 2 * h - 1.0f;

    vertexPosition = uvwCoord.x * patch[0].Pos + uvwCoord.y * patch[1].Pos + uvwCoord.z * patch[2].Pos;
    vertexPosition += fDisplacement *h.x* normal;

    float4 normalcolor= tx[2].SampleLevel(samLinear, output.Tex, 0);
    normalcolor = 2 * normalcolor - 1.0f;
    vnormal = fDisplacement*normalcolor.x * tangent + fDisplacement*normalcolor.y * binormal + normalcolor.z * normal;
    vnormal = normalize(vnormal);
    
    // Calculate the position of the new vertex against the world, view, and projection matrices.
    output.Pos = mul(float4(vertexPosition, 1.0f), World);
    
    output.worldPos = (float3)output.Pos;
    output.depthPos = mul(output.Pos, mLightViewProj);
 //   output.depthPos = mul(output.depthPos, Projection);

    output.ViewDirection = cameraPosition - (float3)output.Pos;
    output.ViewDirection = normalize(output.ViewDirection);
    output.Pos = mul(output.Pos, View);
    output.Pos = mul(output.Pos, Projection);

    output.Norm = mul(vnormal, World);
   

    return output;
}

[domain("tri")]

PixelInputType DS(ConstantOutputType input, float3 uvwCoord : SV_DomainLocation, const OutputPatch<HullOutputType, 3> patch)
{
    float3 vertexPosition;
    float3 vnormal;
    float3 normal;
    float3 tangent;
    float3 binormal;
    PixelInputType output = (PixelInputType)0;

    output.Tex = uvwCoord.x * patch[0].Tex + uvwCoord.y * patch[1].Tex + uvwCoord.z * patch[2].Tex;
    tangent = uvwCoord.x * patch[0].Tangent + uvwCoord.y * patch[1].Tangent + uvwCoord.z * patch[2].Tangent;
    binormal = uvwCoord.x * patch[0].Binormal + uvwCoord.y * patch[1].Binormal + uvwCoord.z * patch[2].Binormal;
    normal = uvwCoord.x * patch[0].Norm + uvwCoord.y * patch[1].Norm + uvwCoord.z * patch[2].Norm;

    float4 h = tx[1].SampleLevel(samLinear, output.Tex, 0);
    h = 2 * h - 1.0f;

    vertexPosition = uvwCoord.x * patch[0].Pos + uvwCoord.y * patch[1].Pos + uvwCoord.z * patch[2].Pos;
    vertexPosition += fDisplacement * h.x * normal;

    float4 normalcolor = tx[2].SampleLevel(samLinear, output.Tex, 0);
    normalcolor = 2 * normalcolor - 1.0f;
    vnormal = fDisplacement * normalcolor.x * tangent + fDisplacement * normalcolor.y * binormal + normalcolor.z * normal;

    // Calculate the position of the new vertex against the world, view, and projection matrices.
    output.Pos = mul(float4(vertexPosition, 1.0f), World);

    output.ViewDirection = cameraPosition - (float3)output.Pos;
    output.ViewDirection = normalize(output.ViewDirection);
    output.Pos = mul(output.Pos, View);
    output.Pos = mul(output.Pos, Projection);

    output.Norm = normalize(mul(vnormal, World));


    return output;
}