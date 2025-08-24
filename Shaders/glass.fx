Texture2D tx[2]: register(t0);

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
};


//--------------------------------------------------------------------------------------
// Vertex Shader
//--------------------------------------------------------------------------------------
PS_INPUT VS(VS_INPUT input)
{
    PS_INPUT output = (PS_INPUT)0;
    output.Pos = input.Pos;
    output.Pos = mul(output.Pos, World);
    output.viewDirection = cameraPosition - (float3)output.Pos;
    output.viewDirection = normalize(output.viewDirection);

    output.Pos = mul(output.Pos, View);
    output.Pos = mul(output.Pos, Projection);

    output.Norm = normalize(mul(input.Norm, World));
    output.Tangent = normalize(mul(input.Tangent, World));
    output.Binormal = normalize(mul(input.Binormal, World));
    output.Tex = input.Tex;
    return output;
}

//--------------------------------------------------------------------------------------
// Pixel Shader
//--------------------------------------------------------------------------------------
float4 PS(PS_INPUT input) : SV_Target
{
    //calculate normal
    float4 normalColor = tx[1].Sample(samLinear, input.Tex);
    normalColor = 2.0f * normalColor - 1.0f;
    float3 nc = (normalColor.x * input.Tangent) + (normalColor.y * input.Binormal) + (normalColor.z * input.Norm);
    nc = normalize(nc);

    float2 refractionTex = nc.xy;

    float4 texColor = tx[0].Sample(samLinear, input.Tex+refractionTex);

    // Calculate the amount of light on this pixel based on the bump map normal value.
    float lightIntensity = saturate(dot(input.Norm, -(float3)vLightDir));

    // Determine the final diffuse color based on the diffuse color and the amount of light intensity.
    float4 color = saturate(vLightColor * lightIntensity);

    // Combine the final bump light color with the texture color.
    color = color * texColor;

    if (lightIntensity > 0)
    {
        // Calculate the reflection vector based on the light intensity, normal vector, and light direction.
        float3 reflection = normalize(2 * lightIntensity * (float3)input.Norm + (float3)vLightDir);

        // Determine the amount of specular light based on the reflection vector, viewing direction, and specular power.
        float specular = pow(saturate(dot(reflection, input.viewDirection)), 16.0f);
        //     Now that we have the amount of specular light at this pixel we then multiply it by the specular intensity from the specular map to get a final value.

                 // Use the specular map to determine the intensity of specular light at this pixel.
        specular = specular * specularIntensity;

             // Add the specular component last to the output color.
            // color.a = 100.0f * (texColor.r + texColor.g + texColor.b);
        color = saturate(color + specular * vLightColor);
    }
    color.a = texColor.a;
    return color;
}