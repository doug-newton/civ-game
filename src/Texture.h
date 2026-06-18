#ifndef TEXTURE_H
#define TEXTURE_H

#include "glad_and_glfw.h"

class Texture {
	public:
		Texture(GLuint id);

		Texture(Texture&& other) noexcept;
		Texture& operator=(Texture&& other);

		Texture(const Texture& other) = delete;
		Texture& operator=(const Texture& other) = delete;

		~Texture();

		GLuint getID() const;

	private:
		GLuint textureID;
};

#endif
