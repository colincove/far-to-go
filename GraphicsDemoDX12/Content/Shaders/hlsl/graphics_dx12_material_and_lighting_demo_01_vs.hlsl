#include "struct_bl_object.hlsl"
#include "struct_bl_material.hlsl"
#include "struct_pass_constants.hlsl"

ConstantBuffer<blObject> gObjConstants : register(b0);
ConstantBuffer<PassConstants> gPassConstants : register(b1);
ConstantBuffer<blMaterial> gMatConstants : register(b2);

void VS(
    float3 iPosL : POSITION,
    float4 iNorm : NORMAL,
    float3 iTan : TANGENT,
    float4 iColor : COLOR,
    float2 iUV : TEXCOORD0,
    out float4 oPosH : SV_POSITION,
    out float4 oColor : COLOR)
{
    // Transform to homogeneous clip space.
    oPosH = mul(float4(iPosL, 1.0f), gObjConstants.World);
    oPosH = mul(oPosH, gPassConstants.gViewProj);
    // Just pass vertex color into the pixel shader.
    oColor = iColor;
}