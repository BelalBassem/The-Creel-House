#version 410 core
// lit.vert - Mazen. Same vertex layout / uniforms as the README contract (5.2).
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;

uniform mat4 u_Model;
uniform mat4 u_View;
uniform mat4 u_Projection;

out vec3 vFragPos;   // position in world space (lights are computed in world space)
out vec3 vNormal;    // normal in world space
out vec2 vUV;

void main() {
    vec4 worldPos = u_Model * vec4(aPos, 1.0);
    vFragPos = worldPos.xyz;
    // normal matrix keeps normals correct under non-uniform scale (Lab 5)
    vNormal = mat3(transpose(inverse(u_Model))) * aNormal;
    vUV = aUV;
    gl_Position = u_Projection * u_View * worldPos;
}
