#pragma once

#include <glm/glm.hpp>

struct DebugPoint
{
	glm::vec3 position;
	glm::vec3 color;
};


struct DebugLine
{
	DebugPoint p1;
	DebugPoint p2;
};