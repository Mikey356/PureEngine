#pragma once

#include "Renderer/Types/Common.h"
#include "Renderer/Types/Texture.h"
#include "Model.h"

namespace AssetManager
{
	void Init();
	Material* GetMaterialByName(const std::string& name);
	Texture* GetTextureByName(const std::string& name);
	Model* GetModel(const std::string& name);
	void CreateModel(const std::string& name, const std::string& path);
	void CreateModel(const std::string& name, const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);
	void Cleanup();
}