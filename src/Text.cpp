#include "Text.h"
#include "ResourceProvider.h"
#include "FontAtlasBuilder.h"
#include <iostream>
#include <vector>

Text::Text(const std::string& text)
	:
		text(text),
		x(320.0f),
		y(240.0f),
		width(32.0f),
		height(52.0f)
{
	projection = glm::ortho(
		 0.0f, 640.0f,
		 480.0f, 0.0f,
		-1.0f, 1.0f
	);
}

void Text::render() {
	if (shader == nullptr) {
		shader = ResourceProvider::getShaderManager().getShader("text");
		//shader = ResourceProvider::getShaderManager().getShader("texture");
	}
	if (texture == nullptr) {
		texture = std::make_shared<Texture>(FontAtlasBuilder::createFontTexture());
	}
	if (vao == nullptr) {
		vao = std::make_shared<TextVao>(createTextVao());
	}
	if (testVao == nullptr) {
		testVao = std::make_shared<Vao>(createNormalUVVao());
	}

	std::string name = "CIV GAME";

	std::vector<float> result;
	result.reserve(name.length() * 6);

	int charsPerRow = 16;

	int offset = 0;

	for (char& c: name) {
		int asciiValue = (int)c;

		int fontRow = asciiValue / charsPerRow;
		int fontCol = asciiValue % charsPerRow;

		result.push_back(x + offset);
		result.push_back(y);
		result.push_back(width);
		result.push_back(height);
		result.push_back(static_cast<float>(fontCol));
		result.push_back(static_cast<float>(fontRow));

		offset += width;
	}

	GLuint vboID = vao->getCharRectVboID();
	glBindBuffer(GL_ARRAY_BUFFER, vboID);
	glBufferSubData(GL_ARRAY_BUFFER, 0, result.size() * 6 * sizeof(float), result.data());

	shader->bind();
	shader->setUniform("projection", projection);
	shader->setUniformTexture("textureUnit", texture->getID());
	vao->render(name.length());
}

TextVao Text::createTextVao() {
	GLuint vaoID;
	glGenVertexArrays(1, &vaoID);
	glBindVertexArray(vaoID);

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

	//	positions
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (GLvoid*)0);
	glEnableVertexAttribArray(0);

	//	uv coords
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (GLvoid*)(2*sizeof(GLfloat)));
	glEnableVertexAttribArray(1);

	GLuint elements[] = {
		0, 1, 2,
		2, 3, 0
	};

	GLsizei numElements = sizeof(elements)/sizeof(GLuint);

	//	element buffer to iterate through base positions and uv coords

	GLuint eboID;
	glGenBuffers(1, &eboID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);

	//	instance buffer for each character's position, dimensions and glyph row+column

	GLuint charRectVboID;
	glGenBuffers(1, &charRectVboID);
	glBindBuffer(GL_ARRAY_BUFFER, charRectVboID);
	glBufferData(GL_ARRAY_BUFFER, 256 * (4 + 2) * sizeof(GLfloat), nullptr, GL_STREAM_DRAW);

	//	instance attribute pointer for character position and dimensions

	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, (4 + 2) * sizeof(GLfloat), (GLvoid*)0);
	glVertexAttribDivisor(2, 1);
	glEnableVertexAttribArray(2);

	//	instance attribute pointer for character row and column number in the font atlas

	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, (4 + 2) * sizeof(GLfloat), (GLvoid*)(4*sizeof(GLfloat)));
	glVertexAttribDivisor(3, 1);
	glEnableVertexAttribArray(3);

	glBindVertexArray(0);

	TextVao vao = {
		vaoID,
		sizeof(elements)/sizeof(GLuint),
		charRectVboID,
		{vboID, eboID, charRectVboID}
	};

	return vao;
}

Vao Text::createNormalUVVao() {
	GLuint vaoID;
	glGenVertexArrays(1, &vaoID);
	glBindVertexArray(vaoID);

	float w = 64.0f;
	float h = 128.0f;
	float x = 100.0f;
	float y = 100.0f;

	GLfloat vertices[] = {
		x + -0.5f * w, h + -0.5f * h, 0.0f, 0.5f,
		 x + 0.5f * w, h + -0.5f * h, 0.0625f, 0.5f,
		 x + 0.5f * w, h +  0.5f * h, 0.0625f, 0.0f,
		x + -0.5f * w, h +  0.5f * h, 0.0f, 0.0f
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
