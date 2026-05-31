#ifndef VAO_H
#define VAO_H

#include "glad/glad.h"

struct VertexArrayObject {
	GLuint vaoID;
	GLsizei numBuffers;
	GLsizei numElements;
	GLuint bufferIDs[32];
};

VertexArrayObject createSquareVao();

#endif
