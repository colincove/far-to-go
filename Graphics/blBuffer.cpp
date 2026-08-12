#include <blBuffer.h>
#include <format>
#include <cstring>
#include <cassert>
#include <Resources/blResources.h>
#include <Resources/blResourceHandleOfType.h>

namespace BoulderLeaf::Graphics
{
	void MarshalBuffer(
		size_t elementCount, 
		const std::vector<BufferElementDescription>& elementDescriptions,
		std::function<const byte*(size_t)> getSourcePointerByIndex,
		std::function<byte*(size_t)> getDestinationPointerByIndex,
		const blBufferElementAdapter& adapter)
	{
		for (size_t i = 0; i < elementCount; ++i)
		{
			byte* destVertex = static_cast<byte*>(getDestinationPointerByIndex(i));
			const byte* srcVertex = static_cast<const byte*>(getSourcePointerByIndex(i));
			
			MarshalBufferElement(
				elementDescriptions,
				destVertex,
				srcVertex,
				adapter
			);
		}
	}

	const blDefaultBufferElementFormatter& blDefaultBufferElementFormatter::Get()
	{
		static blDefaultBufferElementFormatter gDefaultFormatter;
		return gDefaultFormatter;
	}

	size_t blDefaultBufferElementFormatter::SizeOfElement(BufferElementType Type) const
	{
		switch (Type)
		{
		case BufferElementType::Float:
			return sizeof(float);
		case BufferElementType::Float2:
			return sizeof(Math::Vector2);
		case BufferElementType::Float3:
			return sizeof(Math::Vector3);
		case BufferElementType::Float4:
			return sizeof(Math::Vector4);
		case BufferElementType::Matrix3x3:
			return sizeof(Math::Matrix3x3);
		case BufferElementType::Matrix4x4:
			return sizeof(Math::Matrix4x4);
		case BufferElementType::Bool:
			return sizeof(bool);
		case BufferElementType::Int:
			return sizeof(int32_t);
		case BufferElementType::UInt:
			return sizeof(uint32_t);
		case BufferElementType::Half:
			return sizeof(uint16_t);
		case BufferElementType::Double:
			return sizeof(double);
		}

		assert(false);
		return 0;
	}

	BufferFormat blDefaultBufferElementFormatter::GetFormat() const
	{
		return BufferFormat::BoulderLeaf;
	}

	uint64_t blDefaultBufferElementFormatter::SizeOf(const BufferDescription& descriptions) const
	{
		// Ensure the description is for the BoulderLeaf format and compute the total size
		assert(descriptions.format == BufferFormat::BoulderLeaf);
		return GetBufferElementSize(descriptions.elementDescriptions, *this);
	}

	void MarshalBufferElement(
		const std::vector<BufferElementDescription>& elementDescriptions,
		byte* destVertex,
		const byte* srcVertex,
		const blBufferElementAdapter& adapter)
	{
		size_t srcOffset = 0;
		for (const BufferElementDescription& elementDescription : elementDescriptions)
		{
			switch (elementDescription.ElementType)
			{
			case BufferElementType::Float:
			{
				const float& srcElement = *reinterpret_cast<const float*>(srcVertex + srcOffset);
				adapter.MarshalFloat(srcElement, destVertex);
				srcOffset += sizeof(float);
				break;
			}
			case BufferElementType::Bool:
			{
				const bool& srcElement = *reinterpret_cast<const bool*>(srcVertex + srcOffset);
				adapter.MarshalBool(srcElement, destVertex);
				srcOffset += sizeof(bool);
				break;
			}
			case BufferElementType::Float2:
			{
				const Math::Vector2& srcElement = *reinterpret_cast<const Math::Vector2*>(srcVertex + srcOffset);
				adapter.MarshalVector2(srcElement, destVertex);
				srcOffset += sizeof(Math::Vector2);
				break;
			}
			case BufferElementType::Int:
			{
				const int32_t& srcElement = *reinterpret_cast<const int32_t*>(srcVertex + srcOffset);
				adapter.MarshalInt(srcElement, destVertex);
				srcOffset += sizeof(int32_t);
				break;
			}
			case BufferElementType::UInt:
			{
				const uint32_t& srcElement = *reinterpret_cast<const uint32_t*>(srcVertex + srcOffset);
				adapter.MarshalUInt(srcElement, destVertex);
				srcOffset += sizeof(uint32_t);
				break;
			}
			case BufferElementType::Float3:
			{
				const Math::Vector3& srcElement = *reinterpret_cast<const Math::Vector3*>(srcVertex + srcOffset);
				adapter.MarshalVector3(srcElement, destVertex);
				srcOffset += sizeof(Math::Vector3);
				break;
			}
			case BufferElementType::Half:
			{
				const uint16_t& srcElement = *reinterpret_cast<const uint16_t*>(srcVertex + srcOffset);
				adapter.MarshalHalf(srcElement, destVertex);
				srcOffset += sizeof(uint16_t);
				break;
			}
			case BufferElementType::Float4:
			{
				const Math::Vector4& srcElement = *reinterpret_cast<const Math::Vector4*>(srcVertex + srcOffset);
				adapter.MarshalVector4(srcElement, destVertex);
				srcOffset += sizeof(Math::Vector4);
				break;
			}
			case BufferElementType::Double:
			{
				const double& srcElement = *reinterpret_cast<const double*>(srcVertex + srcOffset);
				adapter.MarshalDouble(srcElement, destVertex);
				srcOffset += sizeof(double);
				break;
			}
			case BufferElementType::Matrix3x3:
			{
				const Math::Matrix3x3& srcElement = *reinterpret_cast<const Math::Matrix3x3*>(srcVertex + srcOffset);
				adapter.MarshalMatrix3x3(srcElement, destVertex);
				srcOffset += sizeof(Math::Matrix3x3);
				break;
			}
			case BufferElementType::Matrix4x4:
			{
				const Math::Matrix4x4& srcElement = *reinterpret_cast<const Math::Matrix4x4*>(srcVertex + srcOffset);
				adapter.MarshalMatrix4x4(srcElement, destVertex);
				srcOffset += sizeof(Math::Matrix4x4);
				break;
			}
			default:
				throw std::runtime_error(std::format("Unknown vertex element type {}", static_cast<int>(elementDescription.ElementType)));
			}

			destVertex += adapter.SizeOfElement(elementDescription.ElementType);
		}
	}

	size_t GetBufferElementSize(
		const std::vector<BufferElementDescription>& elementDescriptions,
		const blBufferElementFormatter& adapter)
	{
		size_t elementSize = 0;
		for (const BufferElementDescription& elementDescription : elementDescriptions)
		{
			elementSize += adapter.SizeOfElement(elementDescription.ElementType);
		}

		return elementSize;
	}

	bool BufferElementsContainSemantic(
		const std::vector<BufferElementDescription>& elementDescriptions,
		BufferElementSemantic semantic)
	{
		return std::find_if(elementDescriptions.begin(), elementDescriptions.end(), [&semantic](const BufferElementDescription& desc) 
			{
				return desc.Semantic == semantic;
			}) != elementDescriptions.end();
	}

	uint64_t CalculateBufferElementsSemanticOffset(
		const std::vector<BufferElementDescription>& elementDescriptions,
		BufferElementSemantic semantic,
		const blBufferElementFormatter& adapter)
	{
		assert(BufferElementsContainSemantic(elementDescriptions, semantic));

		uint64_t offset = 0;

		for (const BufferElementDescription& desc : elementDescriptions)
		{
			if (desc.Semantic == semantic)
			{
				break;
			}

			offset += adapter.SizeOfElement(desc.ElementType);
		}

		return offset;
	}

	uint64_t blBufferElementFormatter::SizeOf(const BufferDescription& description) const
	{
		assert(GetFormat() == description.format);
		return GetBufferElementSize(description.elementDescriptions, *this);
	}

	blBufferElementDescriptionResource::blBufferElementDescriptionResource(
		blResourceStream& stream, 
		const BufferElementDescription& element)
		: blBaseResource(stream), 
		mElementType(element.ElementType), 
		mSemantic(element.Semantic),
		mNameStringResource(stream, element.Name)
	{
		
	}

	const std::string_view blBufferElementDescriptionResource::GetName() const
	{
		return mNameStringResource.GetStringView();
	}

	blBufferDescriptionResource::blBufferDescriptionResource(
		blResourceStream& stream,
		const BufferDescription& desc)
		: mFormat(desc.format), 
		mMinStride(desc.minStride), 
		blListDynamicResource(stream, desc.elementDescriptions)
	{

	}

	BufferDescription blBufferDescriptionResource::GetBufferDescription() const
	{
		BufferDescription desc;
		desc.format = mFormat;
		desc.minStride = mMinStride;
		for (const blBufferElementDescriptionResource& elementResource : blBufferDescriptionResource::ConstIterator(this))
		{
			desc.elementDescriptions.push_back({ std::string(elementResource.GetName()), elementResource.mElementType, elementResource.mSemantic });
		}
		return desc;
	}

	blArrayBufferResource::blArrayBufferResource(
		blResourceRefOfType<blBufferDescriptionResource> descriptionResourceRef,
		blResourceRefOfType<blListResource> bufferResourceRef) 
		: blBaseResource(),
		mDescriptionResourceRef(descriptionResourceRef),
		mBufferResourceRef(bufferResourceRef)
	{

	}

	blResourceHandleOfType<blArrayBufferResource> CreateArrayBufferResource(
		blResourceContainer* resourceContainer,
		std::wstring name,
		blResourceRefOfType<blBufferDescriptionResource> descriptionResourceRef,
		uint64_t vertexSize,
		uint32_t vertexCount)
	{
		blResourceHandleOfType<blBufferDescriptionResource> descriptionResourceHandle = resourceContainer->CreateHandleFromRefOfType<blBufferDescriptionResource>(descriptionResourceRef);

		blResourceHandleOfType<blListResource> arrayData = resourceContainer->CreateResourceOfTypeWithDynamicSize<blListResource>(
			name + L"Data",
			vertexCount,
			descriptionResourceHandle->mMinStride == 0 ? vertexSize:EnforceByteStrideLength(vertexSize, 256)
		);

		return resourceContainer->CreateResourceOfType<blArrayBufferResource>(
			name + L"Array",
			descriptionResourceRef,
			arrayData.GetRef()
		);
	}

	blResourceHandleOfType<blArrayBufferResource> CreateArrayBufferResource(
		blResourceContainer* resourceContainer,
		std::wstring name,
		blResourceRefOfType<blBufferDescriptionResource> descriptionResourceRef,
		const void* vertices,
		uint64_t vertexSize,
		uint32_t vertexCount)
	{
		blResourceHandleOfType<blListResource> arrayData = resourceContainer->CreateResourceOfTypeWithDynamicSize<blListResource>(
			name + L"Data",
			vertexCount,
			vertexSize,
			vertices
		);

		return resourceContainer->CreateResourceOfType<blArrayBufferResource>(
			name + L"Array",
			descriptionResourceRef,
			arrayData.GetRef()
		);
	}

	blResourceHandleOfType<blArrayBufferResource> CreateArrayBufferResource(
		blResourceContainer* resourceContainer,
		std::wstring name,
		const blArrayBufferResource& sourceArray,
		const blBufferElementAdapter& adapter)
	{
		blResourceHandleOfType<blListResource> sourceListResourceHandle = blResourceHandleOfType<blListResource>(
			resourceContainer->CreateHandleFromRefOfType<blListResource>(sourceArray.mBufferResourceRef));

		blResourceHandleOfType<blBufferDescriptionResource> sourceDescriptionResourceHandle = blResourceHandleOfType<blBufferDescriptionResource>(
			resourceContainer->CreateHandleFromRefOfType<blBufferDescriptionResource>(sourceArray.mDescriptionResourceRef));

		BufferDescription description = sourceDescriptionResourceHandle->GetBufferDescription();
		description.format = adapter.GetFormat();

		blResourceHandleOfType<blBufferDescriptionResource> translatedDescriptionResourceHandle = resourceContainer->CreateResourceOfTypeWithDynamicSize<blBufferDescriptionResource>(
			name,
			description
		);

		uint64_t translatedSize = adapter.SizeOf(description);
		blResourceHandleOfType<blListResource> arrayData = resourceContainer->CreateResourceOfTypeWithDynamicSize<blListResource>(
			name + L"Data",
			sourceListResourceHandle->mCount,
			translatedDescriptionResourceHandle->mMinStride == 0 ? translatedSize : EnforceByteStrideLength(translatedSize, translatedDescriptionResourceHandle->mMinStride)
		);

		MarshalBuffer(
			sourceListResourceHandle->mCount,
			description.elementDescriptions,
			[&sourceListResourceHandle](size_t index) -> const byte*
			{
				return &sourceListResourceHandle->Get<byte>((uint32_t) index);
			},
			[&arrayData](size_t index) -> byte*
			{
				return &arrayData->GetMutable<byte>((uint32_t) index);
			},
			adapter
		);

		return resourceContainer->CreateResourceOfType<blArrayBufferResource>(
			name + L"Array",
			translatedDescriptionResourceHandle.GetRef(),
			arrayData.GetRef()
		);
	}

	blConstantBufferResource::blConstantBufferResource(blResourceStream& stream,
		blResourceRefOfType<blArrayBufferResource> instanceConstantBuffer,
		std::vector<blResourceRefOfType<blArrayBufferResource>> passConstantBuffers)
		: mInstanceConstantBuffer(instanceConstantBuffer),
		mPassConstantBuffers(stream, passConstantBuffers.size(), passConstantBuffers.data())
	{

	}

	blConstantBufferResourceV2::blConstantBufferResourceV2(blResourceStream& stream,
		std::vector<blConstantBufferResourceV2::ConstantBuffer> passConstantBuffers)
		: mPassConstantBuffers(stream, passConstantBuffers.size(), passConstantBuffers.data())
	{

	}
}