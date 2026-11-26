#include "blGraphicsXmlParsing.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <rapidxml.hpp>
#include <assert.h>
#include <vector>
#include <blShader.h>
#include <blContent.h>

namespace BoulderLeaf::Graphics::XmlParsing
{
	bool ParseShader(blShader& shaderOut, const std::string& filePath)
	{
		using namespace rapidxml;
		shaderOut = blShader();

		std::vector<char> xmlBuffer;

		{
			std::string filepath = Core::GetContentFilePath(filePath);
			std::ifstream file(filepath.c_str(), std::ios::binary);
			if (!file.is_open())
			{
				return false;
			}

			// Read whole file into a std::string (uses heap, not large stack)
			file.seekg(0, std::ios::end);
			std::streamoff size = file.tellg();

			if (size <= 0)
			{
				return false;
			}

			file.seekg(0, std::ios::beg);

			xmlBuffer.resize(static_cast<size_t>(size));
			file.read(&xmlBuffer[0], size);
			xmlBuffer.push_back('\0');
		}

		xml_document<> doc;

		try
		{
			doc.parse<0>(xmlBuffer.data());
		}
		catch (...)
		{
			// parse failed
			return false;
		}

		return true;
	}
}