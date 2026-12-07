#include "Util.h"

#include <filesystem>

namespace Util
{
	const std::string& GetFileNameFromPath(const std::string& path)
	{
		std::filesystem::path fs = path;
		std::string fileName = fs.filename().string();
		return fs.stem().string();
	}
}