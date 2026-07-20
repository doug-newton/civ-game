#ifndef VERTEX_ARRAY_OBJECT
#define VERTEX_ARRAY_OBJECT

#include "glad_and_glfw.h"
#include <initializer_list>

class Vao {
	public:

		Vao();

		Vao(
				GLuint vaoID,
				GLsizei numVertices,
				GLsizei numElements,
				std::initializer_list<GLuint> bufferIDList);

		Vao(Vao&& other) noexcept;
		Vao& operator=(Vao&& other);

		Vao(const Vao& other) = delete;
		Vao& operator=(const Vao& other) = delete;

		~Vao();

		void bind();
		void unbind();

		void drawElements();
		void drawElementsLineLoop();
		void drawArraysLineLoop();
		void drawElementsInstanced(GLsizei numInstances);

	private:

		GLuint vaoID;
		GLsizei numVertices;
		GLsizei numElements;
		GLsizei numBuffers;
		GLuint *bufferIDs;
};

#endif
