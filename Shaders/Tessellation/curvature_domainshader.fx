Texture2D tx: register(t0);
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
    matrix mLightView;
    float4 ambientColor;
    float fShadow;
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
};

struct PixelInputType
{
    float4 Pos : SV_POSITION;
    float3 Norm : NORMAL;
    float2 Tex : TEXCOORD0;
};

////////////////////////////////////////////////////////////////////////////////
// Domain Shader
////////////////////////////////////////////////////////////////////////////////
[domain("tri")]

PixelInputType CurvatureDS(ConstantOutputType input, float3 uvwCoord : SV_DomainLocation, const OutputPatch<HullOutputType, 3> patch)
{
    float3 vertexPosition;
    float3 vnormal = 0;
    float2 tex = 0;
    PixelInputType output = (PixelInputType)0;


    // Determine the position of the new vertex.
    vnormal = uvwCoord.x * patch[0].Norm + uvwCoord.y * patch[1].Norm + uvwCoord.z * patch[2].Norm;
    vnormal = normalize(vnormal);
    tex = uvwCoord.x * patch[0].Tex + uvwCoord.y * patch[1].Tex + uvwCoord.z * patch[2].Tex;
    vertexPosition = uvwCoord.x * patch[0].Pos + uvwCoord.y * patch[1].Pos + uvwCoord.z * patch[2].Pos;
  //  float f = 1.0f;
  //  float x = pow(uvwCoord.x * uvwCoord.y,f) + pow(uvwCoord.y * uvwCoord.z,f) + pow(uvwCoord.z * uvwCoord.x,f);
  //  vertexPosition = vertexPosition+0.5f*x*vnormal;

      // Calculate the position of the new vertex against the world, view, and projection matrices.
    output.Pos = mul(float4(vertexPosition, 1.0f), World);
    output.Pos = mul(output.Pos, View);
    output.Pos = mul(output.Pos, Projection);

    output.Norm = normalize(mul(vnormal, World));

    // Send the input color into the pixel shader.
    output.Tex = tex;

    return output;
}
