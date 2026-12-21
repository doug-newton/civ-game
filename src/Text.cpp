#include "Text.h"
#include "ResourceProvider.h"
#include "FontAtlas.h"
#include <vector>

Text::Text()
	:
		isInit(false),
		position(0.0f, 0.0f, 0.0f),
		charSize(32.0f, 32.0f * FontAtlas::WIDTH_TO_HEIGHT_RATIO),
		text("text"),
		instanceBufferID(0)
{
}

void Text::onLayoutSetPosition(float x, float y) {
	setPosition(x, y);
}

void Text::onLayoutSetSize(float x, float y) {
	setCharHeight(y);
}

void Text::render() {
	if (!isInit) {
		init();
	}

	shader->bind();
	shader->setUniformTexture("textureUnit", texture->getID());

	if (text.size() > 0) {
		vao.drawElementsInstanced(text.size());
	}
}

void Text::setPosition(float x, float y) {
	position.x = x;
	position.y = y;

	if (isInit) {
		loadTextIntoInstanceBuffer();
	}
}

void Text::setCharWidth(float w) {
	charSize.x = w;
	charSize.y = w * FontAtlas::WIDTH_TO_HEIGHT_RATIO;
	size.x = text.size() * w;
	size.y = charSize.y;

	setLayoutRectSize(size.x, size.y);

	if (isInit) {
		loadTextIntoInstanceBuffer();
	}
}

void Text::setCharHeight(float h) {
	charSize.x = h * FontAtlas::HEIGHT_TO_WIDTH_RATIO;
	charSize.y = h;
	size.x = text.size() * charSize.x;
	size.y = h;

	setLayoutRectSize(size.x, size.y);

	if (isInit) {
		loadTextIntoInstanceBuffer();
	}
}

void Text::setText(const std::string& value) {
	text = value;
	size.x = text.size() * charSize.x;
	size.y = charSize.y;

	setLayoutRectSize(size.x, size.y);

	if (isInit) {
		loadTextIntoInstanceBuffer();
	}
}

void Text::init() {
	vao = createVao();
	shader = ResourceProvider::getShaderManager().getShader("text");

	texture = ResourceProvider::getTextureManager().createFromFunction(FontAtlas::createFontTexture);

	if (text.size() > 0) {
		loadTextIntoInstanceBuffer();
	}

	isInit = true;
}

Vao Text::createVao() {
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

	//	element buffer to iterate through base positions and uv coords

	GLuint eboID;
	glGenBuffers(1, &eboID);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);

	//	instance buffer for each character's position, dimensions and glyph row+column

	int maxChars = 32;

	glGenBuffers(1, &instanceBufferID);
	glBindBuffer(GL_ARRAY_BUFFER, instanceBufferID);
	glBufferData(GL_ARRAY_BUFFER, maxChars * (4 + 2) * sizeof(GLfloat), nullptr, GL_STREAM_DRAW);

	//	instance attribute pointer for character position and dimensions

	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, (4 + 2) * sizeof(GLfloat), (GLvoid*)0);
	glVertexAttribDivisor(2, 1);
	glEnableVertexAttribArray(2);

	//	instance attribute pointer for character row and column number in the font atlas

	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, (4 + 2) * sizeof(GLfloat), (GLvoid*)(4*sizeof(GLfloat)));
	glVertexAttribDivisor(3, 1);
	glEnableVertexAttribArray(3);

	glBindVertexArray(0);

	GLsizei numVertices = static_cast<GLsizei>(sizeof(vertices)/sizeof(GLfloat))/sizeof(num_components);
	GLsizei numElements = sizeof(elements)/sizeof(GLuint);

	return {
		vaoID,
		numVertices,
		numElements,
		{vboID, eboID, instanceBufferID}
	};
}

void Text::loadTextIntoInstanceBuffer() {
	int len = text.size();

	//	6 floats per char
	//	(x, y, w, h, col, row)
	int bufferSize = len * 6;

	std::vector<float> buffer;
	buffer.reserve(bufferSize);

	//	center position of the left-most character
	float charX = position.x - ((len - 1) * charSize.x)/2;

	for (int i = 0; i < len; i ++ ) {
		char c = text[i];

		float row, col;
		FontAtlas::getGlyphPosition(c, &row, &col);

		buffer.push_back(charX);
		buffer.push_back(position.y);
		buffer.push_back(charSize.x);
		buffer.push_back(charSize.y);
		buffer.push_back(col);
		buffer.push_back(row);

		charX += charSize.x;
	}

	glBindBuffer(GL_ARRAY_BUFFER, instanceBufferID);
	glBufferSubData(GL_ARRAY_BUFFER, 0, buffer.size() * sizeof(float), buffer.data());
}
