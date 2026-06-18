#version 330 core

layout (location = 0) in vec2 pos;
layout (location = 1) in vec2 tex;

uniform mat4 model = mat4(1.0);
uniform mat4 view = mat4(1.0);
uniform mat4 projection = mat4(1.0);

out vec2 texCoord;

void main() {
	texCoord = tex;
	gl_Position = projection * view * model * vec4(pos.x, pos.y, 1.0, 1.0);
}
