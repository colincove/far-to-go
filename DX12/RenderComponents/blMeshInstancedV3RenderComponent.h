#pragma once

#include <RenderComponents/blRenderComponent.h>
#include <RenderItems/blRenderItemMesh.h>
#include <ResourceCache/blDX12ResourceCachesImpl.h>
#include <blRenderScene.h>

namespace BoulderLeaf::Graphics::DX12
{
	class blMeshInstancedV3RenderComponent : public blRenderComponent<RenderMeshDataInstancedV3>
	{
	private:
		blDX12UploadBufferCache mBufferUploadCache;
	public:
		blMeshInstancedV3RenderComponent(blGlobalRenderData* globalRenderDataPtr);
		virtual ~blMeshInstancedV3RenderComponent() = default;
		virtual void Render(const RenderMeshDataInstancedV3& item) override;
	};
}
