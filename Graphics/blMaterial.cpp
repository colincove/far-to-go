#include <blMaterial.h>

namespace BoulderLeaf::Graphics
{
	blMaterialResource::blMaterialResource(
		blResourceRefOfType<blShaderResource> shaderResourceRef,
		bool instanced)
		: mInstanced(instanced),
		mShaderResourceRef(shaderResourceRef),
		mCustomMaterialData(),
		mCustomMaterialDataElementDescriptionRef()
	{
	}

	blMaterialResource::blMaterialResource(
		blResourceStream& stream,
		blResourceRefOfType<blShaderResource> shaderResourceRef,
		bool instanced,
		uint64_t sizeOfCustomMaterialData,
		blResourceRefOfType<blBufferDescriptionResource> customMaterialDataElementDescriptionRef)
		: mInstanced(instanced), 
		mShaderResourceRef(shaderResourceRef),
		mCustomMaterialData(stream, sizeOfCustomMaterialData),
		mCustomMaterialDataElementDescriptionRef(customMaterialDataElementDescriptionRef)
	{

	}
}