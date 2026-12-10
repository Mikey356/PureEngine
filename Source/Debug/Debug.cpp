#include "Debug.h"

#include "debug_types.h"

#include <vector>

namespace Debug
{

	std::vector<DebugPoint> g_debugPoints;
	std::vector<DebugLine> g_debugLines;

	void BeginFrame()
	{
		g_debugPoints.clear();
		g_debugLines.clear();
	}

	void Update()
	{
		// Update box world matrix 
	}

	void DrawPoint(const glm::vec3& position, const glm::vec3& color)
	{
		DebugPoint& debugPoint = g_debugPoints.emplace_back();
		debugPoint.position = position;
		debugPoint.color = color;
	}
	
	const std::vector<DebugPoint>& GetDebugPoints()
	{
		return g_debugPoints;
	}
	// TO DO
	void DrawLine(const glm::vec3& p1, const glm::vec3& p2, const glm::vec3& color);
	void DrawBox(const glm::mat4& worldMatrix, const glm::vec3& color);
}