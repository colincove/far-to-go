#pragma once

#include <assert.h>
#include <blRenderGroup.h>

namespace BoulderLeaf::Graphics
{
	struct RenderData
	{
		blRenderGroupId group = blRenderGroups::Default;
		eTopologyType topologyType = eTopologyType::TriangleList;
	};
}