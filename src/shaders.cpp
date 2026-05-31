#include "shaders.h"

GLuint createProgram() noexcept(false) {
	GLuint shaderProgramID;

	std::string vertSrc = readAllTextFromFile("res/shaders/basic.vert");
	GLuint vertexShaderID = compileShader(GL_VERTEX_SHADER, vertSrc.c_str());

	std::string fragSrc = readAllTextFromFile("res/shaders/basic.frag");
	GLuint fragmentShaderID = compileShader(GL_FRAGMENT_SHADER, fragSrc.c_str());

	shaderProgramID = glCreateProgram();

	glAttachShader(shaderProgramID, vertexShaderID);
	glAttachShader(shaderProgramID, fragmentShaderID);

	linkProgram(shaderProgramID);

	glDeleteShader(vertexShaderID);
	glDeleteShader(fragmentShaderID);

	return shaderProgramID;
}

GLuint compileShader(GLenum type, const GLchar* source) noexcept(false) {
	GLuint shaderID = glCreateShader(type);
	glShaderSource(shaderID, 1, &source, 0);
	glCompileShader(shaderID);

	GLint compileStatus;
	glGetShaderiv(shaderID, GL_COMPILE_STATUS, &compileStatus);

	if (compileStatus == GL_TRUE) {
		return shaderID;
	}

	GLint infoLogLength;
	glGetShaderiv(shaderID, GL_INFO_LOG_LENGTH, &infoLogLength);

	GLchar infoLog[infoLogLength];
	glGetShaderInfoLog(shaderID, infoLogLength, nullptr, infoLog);

	glDeleteShader(shaderID);

	std::stringstream error;
	error << "shader compilation failed: " << infoLog;

	throw std::runtime_error(error.str());
}

void linkProgram(GLuint shaderProgramID) noexcept(false) {
	glLinkProgram(shaderProgramID);

	GLint linkStatus;
	glGetProgramiv(shaderProgramID, GL_LINK_STATUS, &linkStatus);

	if (linkStatus == GL_TRUE) {
		return;
	}

	GLint infoLogLength;
	glGetProgramiv(shaderProgramID, GL_INFO_LOG_LENGTH, &infoLogLength);

	GLchar infoLog[infoLogLength];
	glGetProgramInfoLog(shaderProgramID, infoLogLength, nullptr, infoLog);  

	glDeleteShader(shaderProgramID);

	std::stringstream error;
	error << "shader linking failed: " << infoLog;

	throw std::runtime_error(error.str());
}

