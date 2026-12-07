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
const float PI = 3.14159265359;

vec3 getNormalFromMap()
{
    vec3 tangentNormal = texture(tex_normal_map, v_uv).xyz * 2.0 - 1.0;

    vec3 Q1  = dFdx(v_worldPos);
    vec3 Q2  = dFdy(v_worldPos);
    vec2 st1 = dFdx(v_uv);
    vec2 st2 = dFdy(v_uv);

    vec3 N   = normalize(v_normal);
    vec3 T  = normalize(Q1*st2.t - Q2*st1.t);
    vec3 B  = -normalize(cross(N, T));
    mat3 TBN = mat3(T, B, N);

    return normalize(TBN * tangentNormal);
}

// ----------------------------------------------------------------------------
float DistributionGGX(vec3 N, vec3 H, float roughness)
{
    float a = roughness*roughness;
    float a2 = a*a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH*NdotH;

    float nom   = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;

    return nom / denom;
}
// ----------------------------------------------------------------------------
float GeometrySchlickGGX(float NdotV, float roughness)
{
    float r = (roughness + 1.0);
    float k = (r*r) / 8.0;

    float nom   = NdotV;
    float denom = NdotV * (1.0 - k) + k;

    return nom / denom;
}
// ----------------------------------------------------------------------------
float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness)
{
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);

    return ggx1 * ggx2;
}
// ----------------------------------------------------------------------------
vec3 fresnelSchlick(float cosTheta, vec3 F0)
{
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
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
	//vec3 worldNormal = normalize(tbn * (normalMap * 2.0 - 1.0));
	vec3 worldNormal = getNormalFromMap();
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
	vec3 lightDir = lightPos - v_worldPos;


	// pbr math 
	vec3 F0 = vec3(0.04); 
	vec3 Lo = vec3(0.0);
    F0 = mix(F0, baseColor, rma.y);
	
	
	vec3 H = normalize(viewPos + lightDir);

    // Cook-Torrance BRDF
    float NDF = DistributionGGX(worldNormal, H, rma.x);   
    float G   = GeometrySmith(worldNormal, viewPos, lightDir, rma.x);      
    vec3 F    = fresnelSchlick(max(dot(H, viewPos), 0.0), F0);
       
    vec3 numerator    = NDF * G * F; 
    float denominator = 4.0 * max(dot(worldNormal, viewPos), 0.0) * max(dot(worldNormal, lightDir), 0.0) + 0.0001; // + 0.0001 to prevent divide by zero
    vec3 specular = numerator / denominator;
    
    // kS is equal to Fresnel
    vec3 kS = F;
    // for energy conservation, the diffuse and specular light can't
    // be above 1.0 (unless the surface emits light); to preserve this
    // relationship the diffuse component (kD) should equal 1.0 - kS.
    vec3 kD = vec3(1.0) - kS;
    // multiply kD by the inverse metalness such that only non-metals 
    // have diffuse lighting, or a linear blend if partly metal (pure metals
    // have no diffuse light).
    kD *= 1.0 - rma.y;	 
	// Diffuse
	vec3 L = normalize(lightPos - v_worldPos);
	vec3 N = worldNormal;
	float ndotl = dot(N, L);
	vec3 diffuse = vec3(ndotl) * lightColor * baseColor;	
	
	// Specular
//	vec3 viewDir = normalize(viewPos - v_worldPos);
//	vec3 reflectDir = reflect(-L, N);
//	float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
//	vec3 specular =  spec *  lightColor;

	// final fragment output
	vec3 radiance = lightColor * attenuation;
	Lo += (kD * baseColor / PI + specular) * radiance * ndotl;

	 vec3 ambient = vec3(0.03) * baseColor * rma.z;

//	vec3 lighting = (diffuse + specular) * attenuation * lightIntensity;
	vec3 lighting = ambient + Lo;

	// HDR tonemapping
	lighting = lighting / (lighting + vec3(1.0));
    // gamma correction
    lighting = pow(lighting, vec3(1.0/2.2)); 

	FragColor = vec4(vec3(lighting), 1.0);
	FragColor = vec4(vec3(worldNormal), 1.0);
}