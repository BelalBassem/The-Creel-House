#version 410 core
in vec3 vNormal;
in vec2 vUV;

uniform sampler2D u_Diffuse;
uniform vec3 u_Tint;       // (1,1,1) = unchanged
uniform vec3 u_Emissive;   // (0,0,0) = no glow

out vec4 FragColor;

void main() {
    vec4 tex = texture(u_Diffuse, vUV);
    if (tex.a < 0.1) discard;                       // cut-out textures (lace, leaves...)
    // Fake "headlight" shading so shapes read in 3D. Not real lighting.
    vec3 n = normalize(vNormal);
    float shade = 0.65 + 0.35 * abs(dot(n, normalize(vec3(0.3, 1.0, 0.5))));
    FragColor = vec4(tex.rgb * u_Tint * shade + u_Emissive, 1.0);
}
