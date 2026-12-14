#version 330 core

in vec2 texCoord;
out vec4 result;

uniform sampler2D textureUnit;

void main() {
	result = texture(textureUnit, texCoord);
}
