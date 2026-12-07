#version 460 core
out vec4 FragColor;

layout(binding = 0) uniform sampler2D tex_color;
layout(binding = 1) uniform sampler2D tex_emi;
layout(binding = 2) uniform sampler2D tex_normal_map;
layout(binding = 3) uniform sampler2D tex_rma;

in vec3 v_worldPos;
in vec3 v_normal;
in vec3 v_tangent;
in vec3 v_bitangent;
in vec2 v_uv;

uniform mat4 u_view;
float GetAttenuation(vec3 lightPos, vec3 fragPos, float lightRadius)
{
	vec3 lightDir = lightPos - fragPos;
	float dist = length(lightDir);
	float invSqr = 1.0 / (dot(lightDir, lightDir) + 1.0);
	float factor = dist/lightRadius;
	float smoothWindow = max(1.0 - factor * factor * factor * factor, 0.0);
	smoothWindow = smoothWindow * smoothWindow;
	return invSqr * smoothWindow;
}

void main()
{
	// Sample materials
	vec3 baseColor = texture(tex_color, v_uv).rgb;
	vec3 normalMap = texture(tex_normal_map, v_uv).rgb;
	vec3 rma = texture(tex_rma, v_uv).rgb;
	vec3 emi = texture(tex_emi, v_uv).rgb;

	// World normal 
	mat3 tbn = mat3(normalize(v_tangent), normalize(v_bitangent), normalize(v_normal));
	vec3 worldNormal = normalize(tbn * (normalMap * 2.0 - 1.0));

	// Camera
	mat4 inverseView = inverse(u_view);
	vec3 camForward = inverseView[2].xyz;
	vec3 viewPos = inverseView[3].xyz;

	// Lighting
	vec3 lightPos = vec3(0.5, 0.5, -1);
	vec3 lightColor = vec3(1.0, 1.0, 1.0);
	float lightIntensity = 2.0;
	float lightRadius = 10.0;
	
	float dist = distance(lightPos, v_worldPos);
	float attenuation = GetAttenuation(lightPos, v_worldPos, lightRadius);
	
	// Diffuse
	vec3 L = normalize(lightPos - v_worldPos);
	vec3 N = worldNormal;
	float ndotl = dot(N, L);
	vec3 diffuse = vec3(ndotl) * lightColor * baseColor;	
	
	// Specular
	vec3 viewDir = normalize(viewPos - v_worldPos);
	vec3 reflectDir = reflect(-L, N);
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
	vec3 specular =  spec *  lightColor;

	// final fragment output
	vec3 lighting = (diffuse + specular) * attenuation * lightIntensity;
	FragColor = vec4(vec3(lighting), 1.0);
	FragColor = vec4(worldNormal, 1.0);
}