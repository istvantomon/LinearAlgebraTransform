Texture2D normalMap: register(t0);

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
};


struct PS_INPUT
{
    float4 posH : SV_POSITION;
    float3 worldPos : TEXCOORD0;
    float3 worldNormal : TEXCOORD1;
    float3 worldTangent : TEXCOORD2;
    float2 uv : TEXCOORD3;
    float3 viewDir : TEXCOORD4;
};


//--------------------------------------------------------------------------------------
// Vertex Shader
//--------------------------------------------------------------------------------------
PS_INPUT VS(VS_INPUT input)
{
    PS_INPUT output;

    // World position
    float4 worldPos = mul(input.Pos, World);
    output.worldPos = worldPos.xyz;

    // World normal & tangent
    output.worldNormal = normalize(mul(float4(input.Norm, 0.0f), World).xyz);
    output.worldTangent = normalize(mul(float4(input.Tangent, 0.0f), World).xyz);

    // View direction in world space
    output.viewDir = normalize(cameraPosition - output.worldPos);

    // Projected position
    output.posH = mul(worldPos, View);
    output.posH = mul(output.posH, Projection);

    output.uv = input.Tex;
    return output;
}

float4 PS(PS_INPUT input) : SV_TARGET
{
     // Bitangent from cross product
    float3 bitangent = cross(input.worldNormal, input.worldTangent);

    // TBN matrix for tangent -> world space
    float3x3 TBN = float3x3(input.worldTangent, bitangent, input.worldNormal);

    // Sample normal map and transform to world space
    float3 n1 = normalMap.Sample(samLinear, input.uv * param3.x + float2(time * 0.02, time * 0.01)).xyz * 2.0 - 1.0;
    float3 n2 = normalMap.Sample(samLinear, input.uv * param3.y - float2(time * 0.015, time * 0.02)).xyz * 2.0 - 1.0;
    float3 normalTS = normalize(n1 + n2);
    float3 normalWS = normalize(mul(normalTS, TBN));

    // Lighting in world space
    float3 lightDirWS =-vLightDir.xyz;

    // Fresnel
    float fresnel = 0.02 + 0.98 * pow(1.0 - saturate(dot(input.viewDir, normalWS)), 5.0);

    // Diffuse & specular
    float diffuse = saturate(dot(normalWS, lightDirWS));
    float3 halfVec = normalize(lightDirWS + input.viewDir);
    float spec = pow(saturate(dot(normalWS, halfVec)), 100.0) * specularIntensity;

    // Colors

    float3 color = lerp(param1.xyz * diffuse, param2.xyz, fresnel);
    color += spec;

    return float4(color, 1.0);
}
