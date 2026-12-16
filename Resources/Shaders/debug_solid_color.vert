#version 460 core
layout (location = 0) in vec3 attrib_pos;
layout (location = 1) in vec3 attrib_normal;

out vec3 v_color;

uniform mat4 u_projection;
uniform mat4 u_view;

void main()
{
	vec4 worldPosition = vec4(attrib_pos, 1.0);
	
	v_color = attrib_normal;

	gl_Position = u_projection * u_view * worldPosition;
}