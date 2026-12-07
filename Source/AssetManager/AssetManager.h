#pragma once

#include "Renderer/Types/Common.h"
#include "Renderer/Types/Texture.h"

namespace AssetManager
{
	void Init();
	Material* GetMaterialByName(const std::string& name);
	Texture* GetTextureByName(const std::string& name);
}