#ifndef TEXT_VAO_H
#define TEXT_VAO_H

#include "glad_and_glfw.h"
#include <initializer_list>

class TextVao {
	public:

		TextVao(
				GLuint vaoID,
				GLsizei numElements,
				GLuint charRectVboID,
				std::initializer_list<GLuint> bufferIDList);

		TextVao(TextVao&& other) noexcept;
		TextVao& operator=(TextVao&& other);

		TextVao(const TextVao& other) = delete;
		TextVao& operator=(const TextVao& other) = delete;

		~TextVao();

		void bind();
		void unbind();

		void render(GLuint numChars);

		GLuint getCharRectVboID();

	private:

		GLuint vaoID;
		GLsizei numElements;
		GLsizei numBuffers;
		GLuint charRectVboID;
		GLuint *bufferIDs;
};

#endif
