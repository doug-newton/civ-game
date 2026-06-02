#include "VertexArrayObject.h"

VertexArrayObject::VertexArrayObject(
		GLuint vaoID,
		GLsizei numElements,
		std::initializer_list<GLuint> bufferIDs
		)
	:
		vaoID(vaoID),
		numElements(numElements),
		numBuffers(bufferIDs.size()),
		bufferIDs(new GLuint[bufferIDs.size()])
{
	GLsizei i = 0;

	for (GLuint bufferID: bufferIDs) {
		this->bufferIDs[i++] = bufferID;
	}
}

VertexArrayObject::VertexArrayObject(VertexArrayObject&& other) noexcept
	:
		vaoID(other.vaoID),
		numElements(other.numElements),
		numBuffers(other.numBuffers),
		bufferIDs(other.bufferIDs)
{
	other.vaoID = 0;
	other.numElements = 0;
	other.numBuffers = 0;
	other.bufferIDs = nullptr;
}

VertexArrayObject& VertexArrayObject::operator=(VertexArrayObject&& other) {
	if (this == &other) return *this;

	glDeleteVertexArrays(1, &vaoID);
	glDeleteBuffers(numBuffers, bufferIDs);
	delete[] bufferIDs;

	vaoID = other.vaoID;
	numElements = other.numElements;
	numBuffers = other.numBuffers;
	bufferIDs = other.bufferIDs;

	other.vaoID = 0;
	other.numElements = 0;
	other.numBuffers = 0;
	other.bufferIDs = nullptr;

	return *this;
}

VertexArrayObject::~VertexArrayObject() {
   glDeleteVertexArrays(1, &vaoID);
   glDeleteBuffers(numBuffers, bufferIDs);
   delete[] bufferIDs;
}

void VertexArrayObject::bind() {
	glBindVertexArray(vaoID);
}

void VertexArrayObject::unbind() {
	glBindVertexArray(0);
}

void VertexArrayObject::render() {
	bind();
	glDrawElements(GL_TRIANGLES, numElements, GL_UNSIGNED_INT, (GLvoid*)(0));
}
