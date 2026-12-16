#pragma once
#include "Renderer/Types/common.h"
#include "Renderer/Types/Texture.h"
#include <vector>
#include <tinyobj_loader.h>
struct Mesh
{
	void Create(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);
	void Upload();

	void Create();
	void UploadVertices(const std::vector<Vertex>& vertices);
	void Cleanup();
	
	size_t GetVertexCount() { return m_vertices.size(); }
	size_t GetIndexCount()  { return m_indices.size(); }
	

	uint32_t m_vao;
	uint32_t m_vbo;
	uint32_t m_ebo;

	std::vector<Vertex> m_vertices;
	std::vector<uint32_t> m_indices;

};