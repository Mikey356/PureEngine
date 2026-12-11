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
	Player& g_player = Game::GetPlayer();
    const std::vector<DebugPoint>& g_debugPoints = Debug::GetDebugPoints();
	// points lol
	Mesh g_pointsMesh;
	std::vector<Vertex> g_pointVertices;
	
	// fast way to create shaders
	std::unordered_map<std::string, Shader> g_shaders;
	std::unordered_map<std::string, Model> g_models;
	
	void CreateShader(const std::string& name, const std::string& vertPath, const std::string& fragPath);
	void CreateModel(const std::string& name, const std::string& path);
	void CreateModel(const std::string& name, const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);
	Shader* GetShader(const std::string& name);
	Model* GetModel(const std::string& name);
	
	void Init()
	{
		glEnable(GL_DEPTH_TEST);

		Debug::BeginFrame();
		CreateModel("Mech", "Resources/Models/Mech.obj");
		CreateShader("QuadShader", "Resources/Shaders/quad.vert", "Resources/Shaders/quad.frag");
		for (const DebugPoint& point : g_debugPoints)
		{
			Vertex& vertex = g_pointVertices.emplace_back();
			vertex.position = point.position;
			vertex.normal = point.color;
			if (g_pointVertices.empty())
			{
				g_pointsMesh.Create(g_pointVertices);
			}
		}
		g_pointsMesh.Upload();
		
	
	}

	void RenderFrame()
	{
		Shader* quadShader = GetShader("QuadShader");
		if (!quadShader) return;
		
		glClearColor(0.4, 0.3, 2, 1.0);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		Camera& camera = g_player.GetCamera();
		glm::mat4 projection = glm::perspective(glm::radians(PURE_FOV), (float)Backend::GetCurrentWindowWidth() / Backend::GetCurrentWindowHeight(), PURE_NEAR_PLANE, PURE_FAR_PLANE);
		glm::mat4 view = camera.GetViewMatrix();
		quadShader->Activate();
		quadShader->SetMat4("u_projection", projection);
		quadShader->SetMat4("u_view", view);

		// Render game objects
		for (GameObject& gameObject : Game::GetGameObjects())
		{
			Model* model = GetModel(gameObject.GetModelName());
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

		// mesh upload is not finding the vertices, or the mesh is not getting the vertices
		std::cout << "The number of vertices in points mesh: '" << g_pointsMesh.GetVertexCount() << "'\n";
		glBindVertexArray(g_pointsMesh.m_vao);
		glPointSize(0.3f);
		glDrawArrays(GL_POINTS, 0, g_pointVertices.size());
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

	void CreateModel(const std::string& name, const std::string& path)
	{
		// Create shader and loads paths
		g_models[name] = Model();
		g_models[name].Load(path);
	}

	void CreateModel(const std::string& name, const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices)
	{
		// Create shader and loads paths
		g_models[name] = Model();
		g_models[name].Load(vertices, indices);
	}

	Shader* GetShader(const std::string& name)
	{
		for (auto& it : g_shaders)
		{
			// if there's a matching shader name, return the shader
			if (it.first == name)
				return &it.second;
			// otherwise, return null pointer
			else
				return nullptr;
		}
	}
	Model* GetModel(const std::string& name)
	{
		for (auto& it : g_models)
		{
			// if there's a matching model name, return the model
			if (it.first == name)
				return &it.second;
		}

		// if all models were not found, return nullptr
		std::cout << "GetModel(..) failed: '" << name << "'\n";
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
		for (auto& it : g_models) it.second.Cleanup();

	}
}