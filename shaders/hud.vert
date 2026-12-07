#version 410 core
// 2D overlay (Karam). Positions are window pixels, origin top-left.
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec4 aColor;

uniform mat4 u_Projection;

out vec4 vColor;

void main() {
    vColor = aColor;
    gl_Position = u_Projection * vec4(aPos, 0.0, 1.0);
}
