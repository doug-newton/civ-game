#version 330 core

layout (location = 0) in vec2 pos;
layout (location = 1) in vec3 col;

uniform mat4 view = mat4(1.0);
uniform mat4 model = mat4(1.0);

out vec4 color;

void main() {
	mat4 transform = view * model;
	color = vec4(col.xyz, 1.0);
	gl_Position = transform * vec4(pos.x, pos.y, 1.0, 1.0);
}
