#version 410 core
// lit.frag - Mazen. Phong lighting, structured like Lab 5 "6_multiple_lights":
// 1 directional light + up to 4 point lights + 1 spotlight (the flashlight).
// Light colors arrive already multiplied by intensity / dimming / tint / flicker
// (see LightSetup::upload), so the shader only does the lighting math.

#define MAX_POINT_LIGHTS 4

struct DirLight {
    vec3 direction;   // direction the light travels (world space)
    vec3 color;
};

struct PointLight {
    vec3 position;
    vec3 color;
    float range;      // distance where the light has faded to zero
};

struct SpotLight {
    vec3 position;
    vec3 direction;
    vec3 color;
    float cutOff;       // cos(inner angle)
    float outerCutOff;  // cos(outer angle)
    float range;
};

in vec3 vFragPos;
in vec3 vNormal;
in vec2 vUV;

uniform sampler2D u_Diffuse;
uniform vec3 u_Tint;
uniform vec3 u_Emissive;
uniform vec3 u_ViewPos;

uniform vec3 u_AmbientColor;   // ambient light color (already scaled)
uniform float u_Shininess;
uniform float u_SpecStrength;

uniform DirLight u_DirLight;
uniform int u_NumPointLights;
uniform PointLight u_PointLights[MAX_POINT_LIGHTS];
uniform SpotLight u_SpotLight;
uniform int u_SpotEnabled;

out vec4 FragColor;

vec3 CalcDirLight(DirLight light, vec3 norm, vec3 viewDir, vec3 albedo) {
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), u_Shininess);
    return light.color * (diff * albedo + spec * u_SpecStrength);
}

vec3 CalcPointLight(PointLight light, vec3 norm, vec3 fragPos, vec3 viewDir, vec3 albedo) {
    vec3 toLight = light.position - fragPos;
    float dist = length(toLight);
    vec3 lightDir = toLight / max(dist, 0.0001);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), u_Shininess);
    // attenuation: falls off gently (~49% at half range) and reaches 0 at 'range'
    float d = dist / max(light.range, 0.001);
    float window = clamp(1.0 - d * d * d * d, 0.0, 1.0);
    float attenuation = window * window / (1.0 + 0.7 * d + 1.8 * d * d);
    return light.color * attenuation * (diff * albedo + spec * u_SpecStrength);
}

vec3 CalcSpotLight(SpotLight light, vec3 norm, vec3 fragPos, vec3 viewDir, vec3 albedo) {
    vec3 toLight = light.position - fragPos;
    float dist = length(toLight);
    vec3 lightDir = toLight / max(dist, 0.0001);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), u_Shininess);
    // soft cone edge (Lab 5): 1 inside the inner cone, fading to 0 at the outer cone
    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.cutOff - light.outerCutOff;
    float cone = clamp((theta - light.outerCutOff) / max(epsilon, 0.0001), 0.0, 1.0);
    // Lab 5 range-50 attenuation so the flashlight clearly illuminates across the room
    float d = dist / max(light.range, 0.001);
    float window = clamp(1.0 - d * d, 0.0, 1.0);
    float attenuation = window / (1.0 + 0.09 * dist + 0.032 * dist * dist);
    return light.color * cone * attenuation * (diff * albedo + spec * u_SpecStrength);
}

void main() {
    vec4 tex = texture(u_Diffuse, vUV);
    if (tex.a < 0.1) discard;
    vec3 albedo = tex.rgb * u_Tint;

    vec3 norm = normalize(vNormal);
    vec3 viewDir = normalize(u_ViewPos - vFragPos);
    // models are single-sided in many packs: light the side facing the viewer
    if (dot(norm, viewDir) < 0.0) norm = -norm;

    vec3 result = u_AmbientColor * albedo;
    result += CalcDirLight(u_DirLight, norm, viewDir, albedo);
    for (int i = 0; i < u_NumPointLights && i < MAX_POINT_LIGHTS; i++)
        result += CalcPointLight(u_PointLights[i], norm, vFragPos, viewDir, albedo);
    if (u_SpotEnabled != 0)
        result += CalcSpotLight(u_SpotLight, norm, vFragPos, viewDir, albedo);

    // emissive is added after lighting so glowing props stay visible in the dark
    FragColor = vec4(result + u_Emissive, 1.0);
}
