#include "Renderer.h"

#include "OpenGL/Essentials/Shader.h"
#include "Backend/Backend.h"
#include "Game/Game.h"
#include "Types/Constants.h"
#include "AssetManager/Model.h"
#include "AssetManager/AssetManager.h"

#include "Debug/Debug.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <unordered_map>

namespace Renderer
{

	RenderMode g_renderMode;
	

	Mesh g_debugPointsMesh;
	Mesh g_debugLinesMesh;
	std::vector<Vertex> g_debugPointVertices;
	std::vector<Vertex> g_debugLineVertices;
	

	std::unordered_map<std::string, Shader> g_shaders;
	
	
	void CreateShader(const std::string& name, const std::string& vertPath, const std::string& fragPath);

	Shader* GetShader(const std::string& name);
	Model* GetModel(const std::string& name);
	
	void Init()
	{
		glEnable(GL_DEPTH_TEST);

		CreateShader("QuadShader", "Resources/Shaders/quad.vert", "Resources/Shaders/quad.frag");
		CreateShader("DebugShader", "Resources/Shaders/debug_solid_color.vert", "Resources/Shaders/debug_solid_color.frag");
		g_debugPointsMesh.Create();
		g_debugLinesMesh.Create();
		
	}

	void RenderFrame()
	{
		Shader* quadShader = GetShader("QuadShader");
		Shader* debugShader = GetShader("DebugShader");
		if (!quadShader) return;
		if (!debugShader) return;

		Player& player = Game::GetPlayer();
		Camera& camera = player.GetCamera();
		const std::vector<DebugPoint>& debugPoints = Debug::GetDebugPoints();
		const std::vector<DebugLine>& debugLines = Debug::GetDebugLines();

		glClearColor(0.4, 0.3, 2, 1.0);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glEnable(GL_DEPTH_TEST);
		glm::mat4 projection = glm::perspective(glm::radians(PURE_FOV), (float)Backend::GetCurrentWindowWidth() / Backend::GetCurrentWindowHeight(), PURE_NEAR_PLANE, PURE_FAR_PLANE);
		glm::mat4 view = camera.GetViewMatrix();
		quadShader->Activate();
		quadShader->SetMat4("u_projection", projection);
		quadShader->SetMat4("u_view", view);
		// Render game objects
		for (GameObject& gameObject : Game::GetGameObjects())
		{
			Model* model = AssetManager::GetModel(gameObject.GetModelName());
			if (!model) continue;

			quadShader->SetMat4("u_model", gameObject.GetWorldMatrix());
			

			for (Mesh& mesh : model->m_meshes)
			{
				Material* mechMat = AssetManager::GetMaterialByName("Mech");
				if (!mechMat) return;

				Texture* baseColorTexture = AssetManager::GetTextureByName(mechMat->baseColor);
				Texture* emissiveTexture = AssetManager::GetTextureByName(mechMat->emissive);
				Texture* normalMapTexture = AssetManager::GetTextureByName(mechMat->rma);
				Texture* rmaTexture = AssetManager::GetTextureByName(mechMat->normalMap);
				if (baseColorTexture) glBindTextureUnit(0, baseColorTexture->GetHandle());
				if (emissiveTexture) glBindTextureUnit(1, emissiveTexture->GetHandle());
				if (normalMapTexture) glBindTextureUnit(2, normalMapTexture->GetHandle());
				if (rmaTexture) glBindTextureUnit(3, rmaTexture->GetHandle());
				glBindVertexArray(mesh.m_vao);
				glDrawElements(GL_TRIANGLES, mesh.GetIndexCount(), GL_UNSIGNED_INT, 0);
			}
				
			
		}

		debugShader->Activate();
		debugShader->SetMat4("u_projection", projection);
		debugShader->SetMat4("u_view", view);

		// Draw points
		g_debugPointVertices.clear();

		for (const DebugPoint& point : debugPoints)
		{
			Vertex& vertex = g_debugPointVertices.emplace_back();
			vertex.position = point.position;
			vertex.normal = point.color;
		}

		
		if (!g_debugPointVertices.empty()) {
			g_debugPointsMesh.UploadVertices(g_debugPointVertices);
		}

		glBindVertexArray(g_debugPointsMesh.m_vao);
		glDisable(GL_DEPTH_TEST);
		glPointSize(5.0f);
		glDrawArrays(GL_POINTS, 0, g_debugPointsMesh.GetVertexCount());

		// Draw lines
		g_debugLineVertices.clear();

		for (const DebugLine& debugLine : debugLines)
		{
			Vertex& v1 = g_debugLineVertices.emplace_back();
			v1.position = debugLine.p1.position;
			v1.normal = debugLine.p1.color;
			
			Vertex& v2 = g_debugLineVertices.emplace_back();
			v2.position = debugLine.p2.position;
			v2.normal = debugLine.p2.color;
		}


		if (!g_debugLineVertices.empty()) {
			g_debugLinesMesh.UploadVertices(g_debugLineVertices);
		}

		glBindVertexArray(g_debugLinesMesh.m_vao);
		glDisable(GL_DEPTH_TEST);
		glDrawArrays(GL_LINES, 0, g_debugLinesMesh.GetVertexCount());

	}

	void HotLoadShaders()
	{
		for (auto& it : g_shaders) {
			it.second.HotLoad();
		}
	}
	void CreateShader(const std::string& name, const std::string& vertPath, const std::string& fragPath)
	{
		// Create shader and loads paths
		g_shaders[name] = Shader();
		g_shaders[name].Load(vertPath, fragPath);
	}


	Shader* GetShader(const std::string& name)
	{
		for (auto& it : g_shaders)
		{
			// if there's a matching shader name, return the shader
			if (it.first == name)
				return &it.second;
		}
		// if all shaders were not found, return null pointer
		std::cout << "GetShader(..) failed: '" << name << "'\n";
		return nullptr;
	}


	void ToggleWireFrame()
	{
		if (g_renderMode == RenderMode::SOLID) {
			g_renderMode = RenderMode::WIREFRAME;
		}
		else {
			g_renderMode = RenderMode::SOLID;
		}
		SetRenderMode(g_renderMode);
	}

	void SetRenderMode(RenderMode renderMode)
	{
		if (renderMode == RenderMode::SOLID)
		{
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		}
		else
		{
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		}
	}


	void Cleanup()
	{
		for (auto& it : g_shaders) it.second.Cleanup();
		AssetManager::Cleanup();
	}
}