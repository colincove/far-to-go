#pragma once

#include <string>

namespace BoulderLeaf::Graphics
{
	class blShader;
}

namespace BoulderLeaf::Graphics::XmlParsing
{
	bool ParseShader(blShader& shaderOut, const std::string& filePath);
}