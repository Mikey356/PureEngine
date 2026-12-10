#include "GameObject.h"

#include "Debug/Debug.h"
#include "Types/Constants.h"

void GameObject::Update(float deltaTime) 
{
	m_worldMatrix = m_transform.ToMat4();
	Debug::DrawPoint(m_transform.position, PURE_COLOR_ORANGE);
}

void GameObject::SetModel(const std::string& modelName) { 
	m_modelName = modelName; 
}



