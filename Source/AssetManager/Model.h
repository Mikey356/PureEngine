#pragma once
#include "Mesh.h"

#include <string>
#include <limits>

struct Model
{
	void Load(const std::string& path);
	void Load(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);
	void Cleanup();

	size_t GetMeshCount() const { return m_meshes.size(); }
	std::vector<Mesh> m_meshes;

	// bounding-box constraints
	glm::vec3 m_aabbMin = glm::vec3(std::numeric_limits<float>::max()); // starting at the highest value
	glm::vec3 m_aabbMax = glm::vec3(std::numeric_limits<float>::lowest()); // starting at the lowest value
};