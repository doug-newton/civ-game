#include "Vao.h"

Vao::Vao()
	:
		vaoID(0),
		numVertices(0),
		numElements(0),
		numBuffers(0),
		bufferIDs(nullptr)
{
}

Vao::Vao(
		GLuint vaoID,
		GLsizei numVertices,
		GLsizei numElements,
		std::initializer_list<GLuint> bufferIDs
		)
	:
		vaoID(vaoID),
		numVertices(numVertices),
		numElements(numElements),
		numBuffers(bufferIDs.size()),
		bufferIDs(new GLuint[bufferIDs.size()])
{
	GLsizei i = 0;

	for (GLuint bufferID: bufferIDs) {
		this->bufferIDs[i++] = bufferID;
	}
}

Vao::Vao(Vao&& other) noexcept
	:
		vaoID(other.vaoID),
		numVertices(other.numVertices),
		numElements(other.numElements),
		numBuffers(other.numBuffers),
		bufferIDs(other.bufferIDs)
{
	other.vaoID = 0;
	other.numVertices = 0;
	other.numElements = 0;
	other.numBuffers = 0;
	other.bufferIDs = nullptr;
}

Vao& Vao::operator=(Vao&& other) {
	if (this == &other) return *this;

	glDeleteVertexArrays(1, &vaoID);
	glDeleteBuffers(numBuffers, bufferIDs);
	delete[] bufferIDs;

	vaoID = other.vaoID;
	numVertices = other.numVertices;
	numElements = other.numElements;
	numBuffers = other.numBuffers;
	bufferIDs = other.bufferIDs;

	other.vaoID = 0;
	other.numVertices = 0;
	other.numElements = 0;
	other.numBuffers = 0;
	other.bufferIDs = nullptr;

	return *this;
}

Vao::~Vao() {
   glDeleteVertexArrays(1, &vaoID);
   glDeleteBuffers(numBuffers, bufferIDs);
   delete[] bufferIDs;
}

void Vao::bind() {
	glBindVertexArray(vaoID);
}

void Vao::unbind() {
	glBindVertexArray(0);
}

void Vao::drawElements() {
	bind();
	glDrawElements(GL_TRIANGLES, numElements, GL_UNSIGNED_INT, (GLvoid*)(0));
}

void Vao::drawElementsLineLoop() {
	bind();
	glDrawElements(GL_LINE_LOOP, numElements, GL_UNSIGNED_INT, (GLvoid*)(0));
}

void Vao::drawArraysLineLoop() {
	bind();
	glDrawArrays(GL_LINE_LOOP, 0, numVertices);
}

void Vao::drawElementsInstanced(GLsizei numInstances) {
	bind();
	glDrawElementsInstanced(GL_TRIANGLES, numElements, GL_UNSIGNED_INT, nullptr, numInstances);
}
