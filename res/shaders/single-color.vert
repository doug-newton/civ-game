#version 330 core

layout (location = 0) in vec2 pos;

uniform vec3 color = vec3(1.0, 1.0, 1.0);

uniform mat4 model = mat4(1.0);
uniform mat4 view = mat4(1.0);
uniform mat4 projection = mat4(1.0);

out vec4 fragColor;

void main() {
	fragColor = vec4(color.xyz, 1.0);
	gl_Position = projection * view * model * vec4(pos.x, pos.y, 1.0, 1.0);
}
