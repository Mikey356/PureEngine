#include "GameObject.h"


void GameObject::Update(float deltaTime) {
	m_worldMatrix = m_transform.ToMat4();
}

void GameObject::SetModel(const std::string& modelName) { 
	m_modelName = modelName; 
}



