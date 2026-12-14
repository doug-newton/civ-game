#version 330 core

layout (location = 0) in vec2 base_pos;
layout (location = 1) in vec2 base_uv;
layout (location = 2) in vec4 instance_rect;
layout (location = 3) in uint sprite_index;

uniform mat4 model = mat4(1.0);
uniform mat4 view = mat4(1.0);
uniform mat4 projection = mat4(1.0);

vec2 tile_size = vec2(0.0625, 0.0625);

out vec2 texCoord;

void main() {
	texCoord = (base_uv + vec2(sprite_index % 16u, sprite_index / 16u)) * tile_size;
	vec2 instance_pos = base_pos * instance_rect.zw + instance_rect.xy;
	gl_Position = projection * view * model * vec4(instance_pos.x, instance_pos.y, 1.0, 1.0);
}
