#include "GameObject.h"

#include "AssetManager/AssetManager.h"
#include "Debug/Debug.h"
#include "Types/Constants.h"

void GameObject::Update(float deltaTime) 
{
	m_worldMatrix = m_transform.ToMat4();
	Debug::DrawAABB(AssetManager::GetModel(GetModelName())->m_aabbMin, AssetManager::GetModel(GetModelName())->m_aabbMax, m_worldMatrix, PURE_COLOR_MINT);
}

void GameObject::SetModelName(const std::string& modelName) { 
	m_modelName = modelName; 
}



