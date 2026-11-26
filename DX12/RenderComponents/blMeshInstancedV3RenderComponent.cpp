#include <blMeshInstancedV3RenderComponent.h>
#include <ResourceCache/blDX12ResourceCachesImpl.h>
#include <ResourceCache/blDX12ResourceCacheInterface.h>
#include <blGlobalRenderData.h>
#include <blDX12MeshGeometry.h>

namespace
{
	using namespace BoulderLeaf;
	using namespace BoulderLeaf::Graphics;
	using namespace BoulderLeaf::Graphics::DX12;
}

namespace BoulderLeaf::Graphics::DX12
{
	blMeshInstancedV3RenderComponent::blMeshInstancedV3RenderComponent(
		blGlobalRenderData* globalRenderDataPtr)
		: blRenderComponent(globalRenderDataPtr, L"blMeshInstancedV2RenderComponent"),
		mBufferUploadCache(globalRenderDataPtr->device.get(), mCommandList.get())
	{

	}

	void blMeshInstancedV3RenderComponent::Render(const RenderMeshDataInstancedV3& renderData)
	{
		if (!renderData.constantBuffers.IsValid())
		{
			return;
		}

		blGlobalRenderData& globalRenderData = *mGlobalRenderData;
		blResourceContainer* container = renderData.mesh.GetContainer();

		const blResourceHandleOfType<blIndexedMeshResource> meshResource = renderData.mesh;
		const blResourceHandleOfType<blArrayBufferResource> meshArrayBufferResource = meshResource.GetContainer()->CreateHandleFromRefOfType<blArrayBufferResource>(meshResource->mArrayBufferResourceRef);
		const blDX12ArrayBufferTranslationCacheData& meshTranslationCacheData = globalRenderData.resourceCacheGlobalInterface->
			GetArrayBufferTranslationCacheData(meshArrayBufferResource);
		const blResourceHandleOfType<blListResource>& translatedVertexListResource = container->CreateHandleFromRefOfType<blListResource>(
			meshTranslationCacheData.translatedArrayBuffer->mBufferResourceRef);
		const blResourceHandleOfType<blListResource>& indexListResource = container->CreateHandleFromRefOfType<blListResource>(
			meshResource->mIndexListRef);

		const blMaterialResource& material = *renderData.material;
		const blResourceHandleOfType<blShaderResource> shaderResourceHandle = 
			renderData.material.GetContainer()->CreateHandleFromRefOfType<blShaderResource>(material.mShaderResourceRef);

		const blDX12ShaderCacheData& shaderCacheData = globalRenderData.resourceCacheGlobalInterface->
			GetShaderCacheData(shaderResourceHandle);

		const blDX12UploadBufferCacheData& vertexUploadCacheData =
			mBufferUploadCache.GetTypedCachedData(translatedVertexListResource);
		const blDX12UploadBufferCacheData& indexUploadCacheData =
			mBufferUploadCache.GetTypedCachedData(indexListResource);
		D3D12_CPU_DESCRIPTOR_HANDLE depthStencilView = globalRenderData.depthBuffer->DepthStencilView();
		D3D12_CPU_DESCRIPTOR_HANDLE backBufferView = globalRenderData.swapChain->CurrentBackBufferView();
		D3D12_VERTEX_BUFFER_VIEW vertexBufferView = vertexUploadCacheData.mUploadBuffer->BufferView();
		D3D12_INDEX_BUFFER_VIEW indexBufferView = indexUploadCacheData.mUploadBuffer->IndexBufferView();

		// Specify the buffers we are going to render to.
		mCommandList->OMSetRenderTargets(1, &backBufferView, true, &depthStencilView);

		mCommandList->SetGraphicsRootSignature(shaderCacheData.shaderData.RootSignature->GetRootSignature().Get());
		mCommandList->IASetVertexBuffers(0, 1, &vertexBufferView);
		mCommandList->IASetIndexBuffer(&indexBufferView);
		mCommandList->IASetPrimitiveTopology(ConvertTopologyTypeToD3DPrimitiveTopology(renderData.topologyType));

		mCommandList->SetPipelineState(shaderCacheData.shaderPSO->GetDX12PSO().Get());

		const UINT cbvDescSize = globalRenderData.device->GetCbvSrvDescriptorSize();
		const blDX12ConstantBufferDescriptorHeapCacheDataV2& constantBufferDescriptorHeap =
			globalRenderData.resourceCacheGlobalInterface->GetConstantBufferDescriptorHeapCacheDataV2(renderData.constantBuffers);

		ID3D12DescriptorHeap* descriptorHeaps[] = { constantBufferDescriptorHeap.descriptorHeap->GetDescriptorHeap().Get() };
		mCommandList->SetDescriptorHeaps((UINT)_countof(descriptorHeaps), descriptorHeaps);

		const int frameResource = globalRenderData.globalRenderFrameContext->GetCurrentFrameResource();

		const UINT cbvStartOfFrameResouceOffset = cbvDescSize 
			* constantBufferDescriptorHeap.numberOfDescriptorsPerFrameResource
			* frameResource;

		blResourceHandleOfType<blListResource> instanceListResource;
		for (const blConstantBufferResourceV2::ConstantBuffer& cb : blListResource::ConstIterator<blConstantBufferResourceV2::ConstantBuffer>(&renderData.constantBuffers->mPassConstantBuffers))
		{
			switch (cb.semantic)
			{
				case blConstantBufferResourceV2::Semantic::Instance:
				{
					blResourceHandleOfType<blArrayBufferResource> instanceArrayResource = container->CreateHandleFromRefOfType<blArrayBufferResource>(cb.arrayRef);
					instanceListResource = container->CreateHandleFromRefOfType<blListResource>(instanceArrayResource->mBufferResourceRef);
					break;
				}
			}
		}

		assert(instanceListResource.IsValid());

		// Determine instance count from the instance constant buffer contained inside constantBuffers
		const size_t instanceCount = instanceListResource->mCount;
		CD3DX12_GPU_DESCRIPTOR_HANDLE cbvStartHandle = CD3DX12_GPU_DESCRIPTOR_HANDLE(constantBufferDescriptorHeap.descriptorHeap->GetDescriptorHeap().Get()->GetGPUDescriptorHandleForHeapStart());

		for (int i = 0; i < (int) instanceCount; ++i)
		{
			CD3DX12_GPU_DESCRIPTOR_HANDLE frameResourceCbvHandle = cbvStartHandle;
			frameResourceCbvHandle.Offset(cbvStartOfFrameResouceOffset);

			int rootTableIndex = 0;
			for (const blDX12ConstantBufferDescriptorHeapCacheDataV2::ConstantBufferDescriptorHeapData& cbData : constantBufferDescriptorHeap.constantBufferDescriptorHeapData)
			{
				if (cbData.semantic == blConstantBufferResourceV2::Semantic::Instance)
				{
					frameResourceCbvHandle.Offset(i * cbvDescSize);//offset to instance data
					mCommandList->SetGraphicsRootDescriptorTable(rootTableIndex, frameResourceCbvHandle);
					frameResourceCbvHandle.Offset((instanceCount - i) * cbvDescSize);//offset to the end of the instance data
				}
				else
				{
					mCommandList->SetGraphicsRootDescriptorTable(rootTableIndex, frameResourceCbvHandle);
					frameResourceCbvHandle.Offset(cbData.descriptorCountPerFrameResource * cbvDescSize);
				}

				rootTableIndex++;
			}

			mCommandList->DrawIndexedInstanced(
				(UINT)indexListResource->mCount,
				1, 0, 0, 0);
		}
	}
}
