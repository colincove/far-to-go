#pragma once

#include <string>

namespace BoulderLeaf::Core
{
	std::string GetConfigFilePath(const std::string& fileName);
	std::string GetContentFilePath(const std::string& fileName);
}