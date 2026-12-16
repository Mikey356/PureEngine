#include "AssetManager.h"

#include "Util/Util.h"

#include <stb_image.h>


#include <unordered_map>
#include <string>
#include <iostream>
#include <filesystem>
#include <sys/stat.h>

namespace AssetManager
{
	std::unordered_map<std::string, Model> g_models;
	std::unordered_map<std::string, Texture> g_textures;
	std::unordered_map<std::string, Material> g_materials;

	void LoadTexturesFromDirectory(const std::string& directoryPath);


	void Init()
	{

		LoadTexturesFromDirectory("D:/Rewrites/PureEngine/Resources/Textures/");

		Material& mechMaterial = g_materials["Mech"];
		mechMaterial.baseColor = "mech_col";
		mechMaterial.emissive = "mech_emi";
		mechMaterial.normalMap = "mech_nrm";
		mechMaterial.rma = "mech_rma";
		CreateModel("Mech", "Resources/Models/Mech.obj");

	}


	void LoadTexturesFromDirectory(const std::string& directoryPath)
	{

		// distinguishes a file from a directory
		struct stat sb;

		// output all files entries within the directory
		for (const auto& entry : std::filesystem::directory_iterator(directoryPath)) {

			std::filesystem::path outfilename = entry.path();
			std::string outfilename_str = outfilename.string();
			const char* path = outfilename_str.c_str();

			if (stat(path, &sb) == 0 && !(sb.st_mode & S_IFDIR))
			{
				std::string fileName = Util::GetFileNameFromPath(path);
				stbi_set_flip_vertically_on_load(true);
				g_textures[fileName] = Texture();
				g_textures[fileName].LoadTexture(path);
				std::cout << "Loaded: " << path << " '" << fileName << "'\n";
			}

			else {
				std::cout << "LoadTexturesFromDirectory(..) failed: '" << directoryPath << "' was not loaded correctly\n";
			}
		}
	}

	Material* GetMaterialByName(const std::string& name)
	{
		auto it = g_materials.find(name);
		if (it != g_materials.end()) {
			return &it->second;
		}
		std::cout << "GetMaterialByName(..) failed: '" << name << "' not found\n";
		return nullptr;
	}

	Texture* GetTextureByName(const std::string& name)
	{
		auto it = g_textures.find(name);
		if (it != g_textures.end()) {
			return &it->second;
		}
		std::cout << "GetTextureByName(..) failed: '" << name << "' not found\n";
		return nullptr;
	}

	Model* GetModel(const std::string& name)
	{
		for (auto& it : g_models)
		{
			// if there's a matching model name, return the model
			if (it.first == name)
				return &it.second;
		}

		// if all models were not found, return nullptr
		std::cout << "GetModel(..) failed: '" << name << "'\n";
		return nullptr;
	}

	void CreateModel(const std::string& name, const std::string& path)
	{
		// Create shader and loads paths
		g_models[name] = Model();
		g_models[name].Load(path);
	}

	void CreateModel(const std::string& name, const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices)
	{
		// Create shader and loads paths
		g_models[name] = Model();
		g_models[name].Load(vertices, indices);
	}
	
	void Cleanup()
	{
		for (auto& it : g_models) it.second.Cleanup();
	}
}