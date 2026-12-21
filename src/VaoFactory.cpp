#include "VaoFactory.h"

std::unordered_map<VaoPrimitive, Vao(*)()> VaoFactory::functionLookup{
	{ VaoPrimitive::COLORFUL_QUAD, VaoFactory::colorfulQuad },
	{ VaoPrimitive::PLAIN_QUAD, VaoFactory::plainQuad },
	{ VaoPrimitive::TEXTURED_QUAD, VaoFactory::texturedQuad },
};

Vao VaoFactory::createPrimitive(VaoPrimitive type) {
	auto functionResult = functionLookup.find(type);

	if (functionResult == functionLookup.end()) {
		return Vao { 0, 0, 0, {} };
	}

	return (*functionResult).second();
}

Vao VaoFactory::colorfulQuad() {
	GLuint vaoID;
	glGenVertexArrays(1, &vaoID);
	glBindVertexArray(vaoID);

	GLsizei num_components = 5;

	GLfloat vertices[] = {
		-0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
		 0.5f, -0.5f, 1.0f, 1.0f, 0.0f,
		 0.5f,  0.5f, 0.0f, 1.0f, 0.0f,
		-0.5f,  0.5f, 0.0f, 0.0f, 1.0f
	};

	GLuint vboID;
	glGenBuffers(1, &vboID);
	glBindBuffer(GL_ARRAY_BUFFER, vboID);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (GLvoid*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (GLvoid*)(2*sizeof(GLfloat)));
	glEnableVertexAttribArray(1);

	GLuint elements[] = {
		0, 1, 2,
		2, 3, 0
	};

	GLuint eboID;
	glGenBuffers(1, &eboID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);

	glBindVertexArray(0);

	GLsizei numVertices = static_cast<GLsizei>(sizeof(vertices)/sizeof(GLfloat))/num_components;
	GLsizei numElements = sizeof(elements)/sizeof(GLuint);

	Vao vao = {
		vaoID,
		numVertices,
		numElements,
		{vboID, eboID}
	};

	return vao;
}

Vao VaoFactory::plainQuad() {
	GLuint vaoID;
	glGenVertexArrays(1, &vaoID);
	glBindVertexArray(vaoID);

	GLsizei num_components = 2;

	GLfloat vertices[] = {
		-0.5f, -0.5f,
		 0.5f, -0.5f,
		 0.5f,  0.5f,
		-0.5f,  0.5f
	};

	GLuint vboID;
	glGenBuffers(1, &vboID);
	glBindBuffer(GL_ARRAY_BUFFER, vboID);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), (GLvoid*)0);
	glEnableVertexAttribArray(0);

	GLuint elements[] = {
		0, 1, 2,
		2, 3, 0
	};

	GLuint eboID;
	glGenBuffers(1, &eboID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);

	glBindVertexArray(0);

	GLsizei numVertices = static_cast<GLsizei>(sizeof(vertices)/sizeof(GLfloat))/num_components;
	GLsizei numElements = sizeof(elements)/sizeof(GLuint);

	Vao vao = {
		vaoID,
		numVertices,
		numElements,
		{vboID, eboID}
	};

	return vao;
}

Vao VaoFactory::texturedQuad() {
	GLuint vaoID;
	glGenVertexArrays(1, &vaoID);
	glBindVertexArray(vaoID);

	GLsizei num_components = 4;

	GLfloat vertices[] = {
		-0.5f, -0.5f, 0.0f, 0.0f,
		 0.5f, -0.5f, 1.0f, 0.0f,
		 0.5f,  0.5f, 1.0f, 1.0f,
		-0.5f,  0.5f, 0.0f, 1.0f
	};

	GLuint vboID;
	glGenBuffers(1, &vboID);
	glBindBuffer(GL_ARRAY_BUFFER, vboID);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (GLvoid*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (GLvoid*)(2*sizeof(GLfloat)));
	glEnableVertexAttribArray(1);

	GLuint elements[] = {
		0, 1, 2,
		2, 3, 0
	};

	GLsizei numVertices = static_cast<GLsizei>(sizeof(vertices)/sizeof(GLfloat))/num_components;
	GLsizei numElements = sizeof(elements)/sizeof(GLuint);

	GLuint eboID;
	glGenBuffers(1, &eboID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);

	glBindVertexArray(0);

	Vao vao = {
		vaoID,
		numVertices,
		numElements,
		{vboID, eboID}
	};

	return vao;
}
