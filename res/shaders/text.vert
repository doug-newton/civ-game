#version 330 core

layout (location = 0) in vec2 base_pos;
layout (location = 1) in vec2 base_uv;
layout (location = 2) in vec4 char_rect;
layout (location = 3) in vec2 tile_pos;

uniform mat4 model = mat4(1.0);
uniform mat4 view = mat4(1.0);
uniform mat4 projection = mat4(1.0);

vec2 tile_size = vec2(0.0625, 0.125);

out vec2 texCoord;

void main() {
	texCoord = (base_uv + tile_pos) * tile_size;

	vec2 char_pos = base_pos * char_rect.zw + char_rect.xy;

	gl_Position = projection * view * model * vec4(char_pos.x, char_pos.y, 1.0, 1.0);
}
