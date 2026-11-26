#include <blContent.h>

#include <filesystem>

namespace
{
	const std::string kContentDirectory = "content/";
}

namespace BoulderLeaf::Core
{
	std::string GetContentFilePath(const std::string& contentPath)
	{
		std::filesystem::path cwd = std::filesystem::current_path();
		return cwd.generic_string() + "/" + kContentDirectory + contentPath;
	}
}