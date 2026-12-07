#version 410 core
// Temporary unlit textured shader (Karam). Same inputs/uniforms as Mazen's lit shader,
// so scenes can be built and tested before lighting is ready.
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;

uniform mat4 u_Model, u_View, u_Projection;

out vec3 vNormal;
out vec2 vUV;

void main() {
    vNormal = mat3(transpose(inverse(u_Model))) * aNormal;
    vUV = aUV;
    gl_Position = u_Projection * u_View * u_Model * vec4(aPos, 1.0);
}
