#include "Model.h"

#define TINYOBJLOADER_DISABLE_FAST_FLOAT
#define TINYOBJLOADER_IMPLEMENTATION
#include "tinyobj_loader.h"

#include "Renderer/Types/Texture.h"

#include <glm/glm.hpp>

#include <iostream>


void Model::Load(const std::string& path)
{
    
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;

    std::string warn;
     std::string err;

    bool ret = tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, path.c_str());
    //if (!warn.empty()) std::cout << warn << '\n';
    //if (!err.empty())  std::cerr << err << '\n';
    //if (!ret)          exit(1);

   
    // Loop over meshes in the model
    for (tinyobj::shape_t& shape : shapes) 
    {
        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;

        vertices.reserve(shape.mesh.indices.size()); // Note, we're resizing vertices vector by the mesh index count which works because there are always more indices than vertices
        indices.reserve(shape.mesh.indices.size());

        // Loop over faces
        size_t index_offset = 0;

        // Loop over the triangles in the model mesh
        for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); f++) 
        {
            size_t vertCount = size_t(shape.mesh.num_face_vertices[f]);

            // Loop over vertices in the face(triangle)
            for (size_t v = 0; v < vertCount; v++) 
            {
                // Access to tinyobj vertex
                tinyobj::index_t idx = shape.mesh.indices[index_offset + v];

                indices.emplace_back(indices.size());

                Vertex& vertex = vertices.emplace_back();
            
                
                // Positions
                vertex.position.x = attrib.vertices[3 * size_t(idx.vertex_index) + 0];
                vertex.position.y = attrib.vertices[3 * size_t(idx.vertex_index) + 1];
                vertex.position.z = attrib.vertices[3 * size_t(idx.vertex_index) + 2];

                // Normals
                if (idx.normal_index >= 0)
                {
                   vertex.normal.x = attrib.normals[3 * size_t(idx.normal_index) + 0];
                   vertex.normal.y = attrib.normals[3 * size_t(idx.normal_index) + 1];
                   vertex.normal.z = attrib.normals[3 * size_t(idx.normal_index) + 2];
                }

                // UVs
                if (idx.texcoord_index >= 0) 
                {
                    vertex.uvs.x = attrib.texcoords[2 * size_t(idx.texcoord_index) + 0];
                    vertex.uvs.y = attrib.texcoords[2 * size_t(idx.texcoord_index) + 1];
                }

                // Update aabb
                m_aabbMin = glm::min(m_aabbMin, vertex.position); // shrinks form highest -> lowest
                m_aabbMax = glm::max(m_aabbMax, vertex.position); // grows from lowest -> highest
            }
           
           index_offset += vertCount;

        }
        
        // Generate Tangents
        for (int j = 0; j < indices.size(); j += 3)
        {
            Vertex& vert0 = vertices[indices[j + 0]];
            Vertex& vert1 = vertices[indices[j + 1]];
            Vertex& vert2 = vertices[indices[j + 2]];

            glm::vec3 deltaPos1 = vert1.position - vert0.position;
            glm::vec3 deltaPos2 = vert2.position - vert0.position;
            glm::vec2 deltaUV1 = vert1.uvs - vert0.uvs;
            glm::vec2 deltaUV2 = vert2.uvs - vert0.uvs;

            const float determinant = deltaUV1.x * deltaUV2.y - deltaUV1.y * deltaUV2.x;
            if (std::abs(determinant) < 1e-8f) {
                continue;
            }

            float r = 1.0f / determinant;
            glm::vec3 tangent = (deltaPos1 * deltaUV2.y - deltaPos2 * deltaUV1.y) * r;
            vert0.tangent = tangent;
            vert1.tangent = tangent;
            vert2.tangent = tangent;
        }
        Mesh& mesh = m_meshes.emplace_back();
        mesh.Create(vertices, indices);
        mesh.Upload();
     
    }
    std::cout << "Loaded models: " << path << '\n';
}


void Model::Load(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices)
{
	m_meshes.clear();
	Mesh& mesh = m_meshes.emplace_back();
	mesh.Create(vertices, indices);
	mesh.Upload();
}

void Model::Cleanup()
{
	for (auto& mesh : m_meshes) mesh.Cleanup();
}