#include "VaoFactory.h"

std::unordered_map<VaoPrimitive, Vao(*)()> VaoFactory::functionLookup{
	{ VaoPrimitive::QUAD, VaoFactory::createSquare }
};

Vao VaoFactory::createPrimitive(VaoPrimitive type) {
	auto functionResult = functionLookup.find(type);

	if (functionResult == functionLookup.end()) {
		return Vao { 0, 0, {} };
	}

	return (*functionResult).second();
}

Vao VaoFactory::createSquare() {
	GLuint vaoID;
	glGenVertexArrays(1, &vaoID);
	glBindVertexArray(vaoID);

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

	GLsizei numElements = sizeof(elements)/sizeof(GLuint);

	GLuint eboID;
	glGenBuffers(1, &eboID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);

	glBindVertexArray(0);

	Vao vao = {
		vaoID,
		sizeof(elements)/sizeof(GLuint),
		{vboID, eboID}
	};

	return vao;
}
