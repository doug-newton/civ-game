#include "shaders.h"

std::string makeVertexShaderPath(const std::string& shaderName);
std::string makeFragmentShaderPath(const std::string& shaderName);

ShaderProgram createProgram(const std::string& name) noexcept(false) {
	GLuint shaderProgramID;

	std::string vertexShaderPath = makeVertexShaderPath(name);
	std::string vertexSource = readAllTextFromFile(vertexShaderPath);
	GLuint vertexShaderID = compileShader(GL_VERTEX_SHADER, vertexSource.c_str());

	std::string fragmentShaderPath = makeFragmentShaderPath(name);
	std::string fragmentSource = readAllTextFromFile(fragmentShaderPath);
	GLuint fragmentShaderID = compileShader(GL_FRAGMENT_SHADER, fragmentSource.c_str());

	shaderProgramID = glCreateProgram();

	glAttachShader(shaderProgramID, vertexShaderID);
	glAttachShader(shaderProgramID, fragmentShaderID);

	linkProgram(shaderProgramID);

	glDeleteShader(vertexShaderID);
	glDeleteShader(fragmentShaderID);

	ShaderProgram program(shaderProgramID);

	return program;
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

std::string makeVertexShaderPath(const std::string& shaderName) {
	return std::string("res/shaders/" + shaderName + ".vert");
}

std::string makeFragmentShaderPath(const std::string& shaderName) {
	return std::string("res/shaders/" + shaderName + ".frag");
}
