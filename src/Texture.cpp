#include "Texture.h"

Texture::Texture(GLuint id)
	:
		textureID(id)
{
}

Texture::Texture(Texture&& other) noexcept
	:
		textureID(other.textureID)
{
	other.textureID = 0;
}

Texture& Texture::operator=(Texture&& other) {
	if (this == &other) {
		return *this;
	}

	textureID = other.textureID;
	other.textureID = 0;

	return *this;
}

Texture::~Texture() {
	glDeleteTextures(1, &textureID);
}

GLuint Texture::getID() const {
	return textureID;
}
