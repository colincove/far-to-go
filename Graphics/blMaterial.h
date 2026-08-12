#pragma once

#include <blShader.h>
#include <Resources/blResources.h>

namespace BoulderLeaf::Graphics
{
	struct blMaterialData
	{
		float test; // need at least 1 value. Otherwise, crash. 
		//TODO: Fill in with data fields corrospinding to blMaterial in shader. 
	};

	static const std::vector<BufferElementDescription> blMaterialDataElementDescriptions =
	{
		{"test", BufferElementType::Float, BufferElementSemantic::None }
	};

	struct blMaterialResource : public blBaseResource
	{
		bool mInstanced;
		blResourceRefOfType<blShaderResource> mShaderResourceRef;
		blMaterialData mMaterialData;
		blOpaqueResource mCustomMaterialData;
		blResourceRefOfType<blBufferDescriptionResource> mCustomMaterialDataElementDescriptionRef;

		blMaterialResource(
			blResourceRefOfType<blShaderResource> shaderResourceRef,
			bool instanced);

		blMaterialResource(
			blResourceStream& stream,
			blResourceRefOfType<blShaderResource> shaderResourceRef,
			bool instanced,
			uint64_t sizeOfCustomMaterialData,
			blResourceRefOfType<blBufferDescriptionResource> customMaterialDataElementDescriptionRef);
	};
}