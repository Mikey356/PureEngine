#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include <string>
struct Vertex
{
	Vertex() = default;
	
	Vertex(float x, float y, float z) {
		position = glm::vec3(x, y, z);
	}
	
	glm::vec3 position = glm::vec3(0.0f);
	glm::vec3 normal = glm::vec3(0.0f);
	glm::vec2 uvs = glm::vec3(0.0f);
	glm::vec3 tangent = glm::vec3(0.0f);
};

struct Material
{
	std::string baseColor = "undefined";
	std::string emissive  = "undefined";
	std::string normalMap = "undefined";
	std::string rma = "undefined";
}; 

