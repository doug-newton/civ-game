#include "TextureFactory.h"
#include "stb_image.h"
#include <iostream>
#include "FontAtlasBuilder.h"

Texture TextureFactory::loadFromFile(const std::string& name) {
	std::string path("res/textures/" + name + ".png");

	stbi_set_flip_vertically_on_load(true);

	int width, height, num_channels;
	unsigned char *data = stbi_load(path.c_str(), &width, &height, &num_channels, 0);

	GLuint textureID;

	glGenTextures(1, &textureID);

	glBindTexture(GL_TEXTURE_2D, textureID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glBindTexture(GL_TEXTURE_2D, 0);

	Texture result(textureID);

	stbi_image_free(data);

	return result;
}

Texture TextureFactory::loadFont() {
	return FontAtlasBuilder::createFontTexture();
}
