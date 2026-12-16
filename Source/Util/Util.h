#pragma once

#include <string>

namespace Util
{
	std::string GetFileNameFromPath(const std::string& path);
	void LoadFilesFromDirectory(/*const std::string& directory*/);
	void RayAABBIntersection();
}