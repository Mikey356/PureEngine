#pragma once

#include "Math/Transform.h"
#include "Renderer/Types/Common.h"

#include <string>

struct GameObject
{
	void Update(float deltaTime);

	void SetModelName(const std::string& modelName);

	void SetPosition(const glm::vec3& position) { m_transform.position = position; }
	void SetRotation(const glm::vec3& rotation) { m_transform.rotation = rotation; }
	void SetScale(const glm::vec3& scale)       { m_transform.scale = scale; }
	
	const std::string& GetModelName() const		{ return m_modelName; }
	const glm::vec3& GetPosition() const		{ return m_transform.position; }
	const glm::vec3& GetRotation() const		{ return m_transform.rotation; }
	const glm::vec3& GetScale()	   const		{ return m_transform.scale; }
	const glm::mat4& GetWorldMatrix() const		{ return m_worldMatrix; }

private:
	std::string m_modelName = "undefined";
	std::string m_materialName = "undefined";
	Transform m_transform;
	glm::mat4 m_worldMatrix = glm::mat4(1.0f);
};