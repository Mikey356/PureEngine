#version 460 core
layout (location = 0) in vec3 attrib_pos;
layout (location = 1) in vec3 attrib_normal;
layout (location = 2) in vec2 attrib_uvs;
layout (location = 3) in vec3 attrib_tangent;

out vec3 v_color;
out vec3 v_worldPos;
out vec3 v_normal;
out vec3 v_tangent;
out vec3 v_bitangent;

out vec2 v_uv;
uniform mat4 u_projection;
uniform mat4 u_view;
uniform mat4 u_model;

void main()
{
	vec4 worldPosition = u_model * vec4(attrib_pos, 1.0);
	
	mat4 modelMatrix = u_model;
	mat4 inverseModelMatrix = inverse(modelMatrix);
	mat4 normalMatrix = transpose(inverseModelMatrix);

	v_normal = normalize(normalMatrix * vec4(attrib_normal, 0)).xyz;
	v_tangent = normalize(normalMatrix * vec4(attrib_tangent, 0)).xyz;
	v_bitangent = normalize(cross(v_normal, v_tangent));
	v_uv = attrib_uvs;
	v_worldPos = worldPosition.xyz;

	gl_Position = u_projection * u_view * worldPosition;
}