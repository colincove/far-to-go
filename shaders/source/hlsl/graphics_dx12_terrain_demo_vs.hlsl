#include "struct_pass_constants.hlsl"
#include "struct_terrain_instance.hlsl"

ConstantBuffer<TerrainInstance> gObjConstants : register(b0);
ConstantBuffer<PassConstants> gPassContants : register(b1);

void VS(
    float iHeight       : HEIGHT,
    float4 iNormal      : NORMAL,
    uint vertexID       : SV_VertexID,
    out float4 oPosH    : SV_POSITION,
    out float4 oNormal  : NORMAL,
    out float4 oColor   : COLOR)
{
    
    uint sizePlusOne = gObjConstants.Size + 1;
    
    float scale = gObjConstants.Scale;
    
    uint vertexIdPlusSize = vertexID + sizePlusOne;
    uint moduloResult = vertexIdPlusSize % sizePlusOne;
    
    float devideForY = vertexID / sizePlusOne;
    uint rounded = round(devideForY);
    
    oPosH = float4(
        moduloResult * gObjConstants.Scale,
        iHeight * scale,
        rounded * gObjConstants.Scale,
        1.0f);
    
    oPosH = mul(oPosH, gObjConstants.WorldViewProj);
   
    float HeightRange = gObjConstants.MaxHeight - gObjConstants.MinHeight;
    float HeightValueFromMin = iHeight - gObjConstants.MinHeight;
    float HeightFraction = HeightValueFromMin / HeightRange;
    oColor = float4(HeightFraction, HeightFraction / 2, HeightFraction / 2, 1.0f);
}