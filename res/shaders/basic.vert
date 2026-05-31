#version 330 core

layout (location = 0) in vec2 pos;
layout (location = 1) in vec3 col;

out vec4 color;

void main() {
	color = vec4(col.xyz, 1.0);
	gl_Position = vec4(pos.x, pos.y, 1.0, 1.0);
}
