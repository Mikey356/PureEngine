#pragma once
#define GLM_FORCE_SWIZZLE 

#include <glm/vec3.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

struct Point
{
	Point() = default;
	Point(float x, float y, float z) {
		position = glm::vec3(x, y, z);
	}
	glm::vec3 position = glm::vec3(0.0f);

	float radius = 1.0f;
};
struct Transform
{
	glm::vec3 position = glm::vec3(0.0f);
	glm::vec3 rotation = glm::vec3(0.0f);
	glm::vec3 scale = glm::vec4(1.0f);


	glm::mat4 ToMat4() const
	{
		glm::mat4 mat = glm::translate(glm::mat4(1.0f), position);
		mat *= glm::mat4_cast(glm::quat(rotation));
		mat = glm::scale(mat, scale);
		return mat;
	}
};