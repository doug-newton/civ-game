#version 330 core

in vec2 texCoord;
out vec4 result;

uniform sampler2D textureUnit;

void main() {
	vec4 color = vec4(0, 0, 0, 1);

	vec4 sample_color = texture(textureUnit, texCoord);

	result = color * sample_color.r;
}
