#include "ShaderFactory.h"
#include "glad_and_glfw.h"
#include "files.h"
#include <vector>

Shader ShaderFactory::loadFromFiles(const std::string& stem) noexcept(false) {
	GLuint shaderProgramID;

	std::string vertexShaderPath = makeVertexShaderPath(stem);
	std::string vertexSource = readAllTextFromFile(vertexShaderPath);
	GLuint vertexShaderID = compileShader(GL_VERTEX_SHADER, vertexSource.c_str());

	std::string fragmentShaderPath = makeFragmentShaderPath(stem);
	std::string fragmentSource = readAllTextFromFile(fragmentShaderPath);
	GLuint fragmentShaderID = compileShader(GL_FRAGMENT_SHADER, fragmentSource.c_str());

	shaderProgramID = glCreateProgram();

	glAttachShader(shaderProgramID, vertexShaderID);
	glAttachShader(shaderProgramID, fragmentShaderID);

	linkProgram(shaderProgramID);

	glDeleteShader(vertexShaderID);
	glDeleteShader(fragmentShaderID);

	Shader program(shaderProgramID);

	return program;
}

GLuint ShaderFactory::compileShader(GLenum type, const GLchar* source) noexcept(false) {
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

	std::vector<GLchar> infoLog(infoLogLength);
	glGetShaderInfoLog(shaderID, infoLogLength, nullptr, infoLog.data());

	glDeleteShader(shaderID);

	std::stringstream error;
	error << "shader compilation failed: " << infoLog.data();

	throw std::runtime_error(error.str());
}

void ShaderFactory::linkProgram(GLuint shaderProgramID) noexcept(false) {
	glLinkProgram(shaderProgramID);

	GLint linkStatus;
	glGetProgramiv(shaderProgramID, GL_LINK_STATUS, &linkStatus);

	if (linkStatus == GL_TRUE) {
		return;
	}

	GLint infoLogLength;
	glGetProgramiv(shaderProgramID, GL_INFO_LOG_LENGTH, &infoLogLength);

	std::vector<GLchar> infoLog(infoLogLength);
	glGetProgramInfoLog(shaderProgramID, infoLogLength, nullptr, infoLog.data());  

	glDeleteShader(shaderProgramID);

	std::stringstream error;
	error << "shader linking failed: " << infoLog.data();

	throw std::runtime_error(error.str());
}

std::string ShaderFactory::makeVertexShaderPath(const std::string& stem) {
	return std::string("res/shaders/" + stem + ".vert");
}

std::string ShaderFactory::makeFragmentShaderPath(const std::string& stem) {
	return std::string("res/shaders/" + stem + ".frag");
}
