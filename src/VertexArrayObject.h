#ifndef VERTEX_ARRAY_OBJECT
#define VERTEX_ARRAY_OBJECT

#include "glad_and_glfw.h"
#include <initializer_list>

class VertexArrayObject {
	public:

		VertexArrayObject(
				GLuint vaoID,
				GLsizei numElements,
				std::initializer_list<GLuint> bufferIDList);

		VertexArrayObject(VertexArrayObject&& other) noexcept;
		VertexArrayObject& operator=(VertexArrayObject&& other);

		VertexArrayObject(const VertexArrayObject& other) = delete;
		VertexArrayObject& operator=(const VertexArrayObject& other) = delete;

		~VertexArrayObject();

		void bind();
		void unbind();

		void render();

	private:

		GLuint vaoID;
		GLsizei numElements;
		GLsizei numBuffers;
		GLuint *bufferIDs;
};

#endif
