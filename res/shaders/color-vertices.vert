#version 330 core

layout (location = 0) in vec2 pos;
layout (location = 1) in vec3 col;

uniform mat4 model = mat4(1.0);
uniform mat4 view = mat4(1.0);
uniform mat4 projection = mat4(1.0);

out vec4 fragColor;

void main() {
	fragColor = vec4(col.xyz, 1.0);
	gl_Position = projection * view * model * vec4(pos.x, pos.y, 1.0, 1.0);
}
