#include "Util.h"

#include <filesystem>
#include <sys/stat.h>
#include <iostream>

namespace Util
{
	std::string GetFileNameFromPath(const std::string& path)
	{
		std::filesystem::path fs = path;
		std::string fileName = fs.filename().string();
		return fs.stem().string();
	}

	void LoadFilesFromDirectory(const std::string& directory)
	{

		// distinguishes a file from a directory
		struct stat sb;
		std::string path = "D:/Rewrites/PureEngine/Resources/Textures/";
		// output all files entries within the directory
		for (const auto& entry : std::filesystem::directory_iterator(path)) {

			std::filesystem::path outfilename = entry.path();
			std::string outfilename_str = outfilename.string();
			const char* path = outfilename_str.c_str();

			if (stat(path, &sb) == 0 && !(sb.st_mode & S_IFDIR))
				std::cout << path << std::endl;
		}
	}

	void RayAABBIntersection()
	{

	}
	
}