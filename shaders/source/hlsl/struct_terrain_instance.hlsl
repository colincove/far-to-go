struct TerrainInstance
{
    float4x4 World;
    float Scale;
    uint Size;
    float MinHeight;
    float MaxHeight;
    float4x4 WorldViewProj;
    float4x4 WorldViewProjInverseTranspose;
    uint matIndex;
};