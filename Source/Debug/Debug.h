#pragma once

#include "debug_types.h"

#include <vector>

namespace Debug
{
	
	const std::vector<DebugPoint>& GetDebugPoints();
	void BeginFrame();
	void Update();
	void DrawPoint(const glm::vec3& position, const glm::vec3& color);
	void DrawLine(const glm::vec3& p1, const glm::vec3& p2, const glm::vec3& color);
	void DrawBox(const glm::mat4& worldMatrix, const glm::vec3& color);
	
}