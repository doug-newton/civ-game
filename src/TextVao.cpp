#include "TextVao.h"

TextVao::TextVao(
		GLuint vaoID,
		GLsizei numElements,
		GLuint charRectVboID,
		std::initializer_list<GLuint> bufferIDs
		)
	:
		vaoID(vaoID),
		numElements(numElements),
		numBuffers(bufferIDs.size()),
		charRectVboID(charRectVboID),
		bufferIDs(new GLuint[bufferIDs.size()])
{
	GLsizei i = 0;

	for (GLuint bufferID: bufferIDs) {
		this->bufferIDs[i++] = bufferID;
	}
}

TextVao::TextVao(TextVao&& other) noexcept
	:
		vaoID(other.vaoID),
		numElements(other.numElements),
		numBuffers(other.numBuffers),
		charRectVboID(other.charRectVboID),
		bufferIDs(other.bufferIDs)
{
	other.vaoID = 0;
	other.numElements = 0;
	other.numBuffers = 0;
	other.charRectVboID = 0;
	other.bufferIDs = nullptr;
}

TextVao& TextVao::operator=(TextVao&& other) {
	if (this == &other) return *this;

	glDeleteVertexArrays(1, &vaoID);
	glDeleteBuffers(numBuffers, bufferIDs);
	delete[] bufferIDs;

	vaoID = other.vaoID;
	numElements = other.numElements;
	numBuffers = other.numBuffers;
	charRectVboID = other.charRectVboID;
	bufferIDs = other.bufferIDs;

	other.vaoID = 0;
	other.numElements = 0;
	other.numBuffers = 0;
	other.charRectVboID = 0;
	other.bufferIDs = nullptr;

	return *this;
}

TextVao::~TextVao() {
   glDeleteVertexArrays(1, &vaoID);
   glDeleteBuffers(numBuffers, bufferIDs);
   delete[] bufferIDs;
}

void TextVao::bind() {
	glBindVertexArray(vaoID);
}

void TextVao::unbind() {
	glBindVertexArray(0);
}

void TextVao::render(GLuint numChars) {
	bind();
	//glDrawElements(GL_TRIANGLES, numElements, GL_UNSIGNED_INT, (GLvoid*)(0));
	glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr, numChars);
}

GLuint TextVao::getCharRectVboID() {
	return charRectVboID;
}
