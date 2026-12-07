#include "AssetManager.h"

#include "Util/Util.h"

#include <stb_image.h>

#include <unordered_map>
#include <string>
#include <iostream>

namespace AssetManager
{
	std::unordered_map<std::string, Texture> g_textures;
	std::unordered_map<std::string, Material> g_materials;

	void Load(const std::string& path);
	

	void Init()
	{
		
		Load("Resources/Textures/mech_col.jpg");
		Load("Resources/Textures/mech_emi.jpg");
		Load("Resources/Textures/mech_nrm.jpg");
		Load("Resources/Textures/mech_rma.jpg");
		
		Material& mechMaterial = g_materials["Mech"];
		mechMaterial.baseColor = "mech_col";
		mechMaterial.emissive = "mech_emi";
		mechMaterial.normalMap= "mech_nrm";
		mechMaterial.rma= "mech_rma";


	}

	void Load(const std::string& path) 
	{
		std::string fileName = Util::GetFileNameFromPath(path);
		stbi_set_flip_vertically_on_load(true);
		g_textures[fileName] = Texture();
		g_textures[fileName].LoadTexture(path);
		std::cout << "Loaded: " << path << " '" << fileName << "'\n";
		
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

	
	
}