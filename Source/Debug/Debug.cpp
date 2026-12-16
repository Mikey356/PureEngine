#include "Debug.h"

#include <glm/common.hpp>

#include <vector>
#include <iostream> 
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
		//std::cout << "Total debug points: '" << g_debugPoints.size() << "'\n";
	}
	
	const std::vector<DebugPoint>& GetDebugPoints()
	{
		return g_debugPoints;
	}

	const std::vector<DebugLine>& GetDebugLines()
	{
		return g_debugLines;
	}
	void DrawLine(const glm::vec3& p1, const glm::vec3& p2, const glm::vec3& color)
	{
		DebugLine& debugLine = g_debugLines.emplace_back();
		debugLine.p1.position = p1;
		debugLine.p1.color = color;

		debugLine.p2.position = p2;
		debugLine.p2.color = color;

	}

	void DrawBox(const glm::mat4& worldMatrix, const glm::vec3& color)
	{

		glm::vec3 p1 = worldMatrix * glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
		glm::vec3 p2 = worldMatrix * glm::vec4(1.0f, -1.0f, 1.0f, 1.0f);
		glm::vec3 p3 = worldMatrix * glm::vec4(1.0f, -1.0f, -1.0f, 1.0f);
		glm::vec3 p4 = worldMatrix * glm::vec4(-1.0f, 1.0f, 1.0f, 1.0f);
		glm::vec3 p5 = worldMatrix * glm::vec4(-1.0f, -1.0f, 1.0f, 1.0f);
		glm::vec3 p6 = worldMatrix * glm::vec4(-1.0f, -1.0f, -1.0f, 1.0f);
		glm::vec3 p7 = worldMatrix * glm::vec4(-1.0f, 1.0f, -1.0f, 1.0f);
		glm::vec3 p8 = worldMatrix * glm::vec4(1.0f, 1.0f, -1.0f, 1.0f);


		DrawLine(p1, p2, color);
		DrawLine(p2, p5, color);
		DrawLine(p5, p4, color);
		DrawLine(p4, p1, color);
		DrawLine(p1, p8, color);
		DrawLine(p2, p3, color);
		DrawLine(p3, p8, color);
		DrawLine(p4, p7, color);
		DrawLine(p7, p8, color);
		DrawLine(p7, p6, color);
		DrawLine(p6, p5, color);
		DrawLine(p6, p3, color);

	}

	void DrawBox(const Transform& worldTransform, const glm::vec3& color)
	{
		DrawBox(worldTransform.ToMat4(), color);
	}

	void DrawAABB(const glm::vec3& aabbMin, const glm::vec3& aabbMax, const glm::mat4& worldMatrix, const glm::vec3& color)
	{
		
		/*glm::vec3 p1 = worldMatrix * glm::vec4(aabbMin.x, aabbMin.y, aabbMin.z, 1.0f);
		glm::vec3 p2 = worldMatrix * glm::vec4(aabbMax.x, aabbMax.y, aabbMax.z, 1.0f);
		glm::vec3 p3 = worldMatrix * glm::vec4(1.0f, -.5f, -.5f, 1.0f);
		glm::vec3 p4 = worldMatrix * glm::vec4(-.5f, -.5f, 3.0f, 1.0f);
		glm::vec3 p5 = worldMatrix * glm::vec4(1.0f, -.5f, 3.0f, 1.0f);
		glm::vec3 p6 = worldMatrix * glm::vec4(-.5f, 2.0f, -.5f, 1.0f);
		glm::vec3 p7 = worldMatrix * glm::vec4(-.5f, 2.0f, 3.0f, 1.0f);
		glm::vec3 p8 = worldMatrix * glm::vec4(1.0f, 2.0f, -.5f, 1.0f);*/

	/*	DrawLine(p1, p3, color);
		DrawLine(p3, p8, color);
		DrawLine(p8, p6, color);
		DrawLine(p6, p7, color);
		DrawLine(p7, p2, color);
		DrawLine(p1, p6, color);
		DrawLine(p1, p4, color);
		DrawLine(p7, p4, color);
		DrawLine(p8, p2, color);
		DrawLine(p2, p5, color);
		DrawLine(p3, p5, color);
		DrawLine(p4, p5, color);*/

		glm::vec3 p1 = worldMatrix * glm::vec4(aabbMin.x, aabbMax.y, aabbMax.z, 1.0f);
		glm::vec3 p2 = worldMatrix * glm::vec4(aabbMax.x, aabbMax.y, aabbMax.z, 1.0f);
		glm::vec3 p3 = worldMatrix * glm::vec4(aabbMin.x, aabbMin.y, aabbMax.z, 1.0f);
		glm::vec3 p4 = worldMatrix * glm::vec4(aabbMax.x, aabbMin.y, aabbMax.z, 1.0f);
		glm::vec3 p5 = worldMatrix * glm::vec4(aabbMin.x, aabbMax.y, aabbMin.z, 1.0f);
		glm::vec3 p6 = worldMatrix * glm::vec4(aabbMax.x, aabbMax.y, aabbMin.z, 1.0f);
		glm::vec3 p7 = worldMatrix * glm::vec4(aabbMin.x, aabbMin.y, aabbMin.z, 1.0f);
		glm::vec3 p8 = worldMatrix * glm::vec4(aabbMax.x, aabbMin.y, aabbMin.z, 1.0f);

		DrawLine(p1, p2, color);
		DrawLine(p3, p4, color);
		DrawLine(p5, p6, color);
		DrawLine(p7, p8, color);
		DrawLine(p1, p3, color);
		DrawLine(p2, p4, color);
		DrawLine(p5, p7, color);
		DrawLine(p6, p8, color);
		DrawLine(p1, p5, color);
		DrawLine(p2, p6, color);
		DrawLine(p3, p7, color);
		DrawLine(p4, p8, color); 
	}

	void DrawAABB(const glm::vec3& aabbMin, const glm::vec3& aabbMax, const Transform& worldTransform, const glm::vec3& color)
	{
		DrawAABB(aabbMin, aabbMax, worldTransform.ToMat4(), color);
	}

}