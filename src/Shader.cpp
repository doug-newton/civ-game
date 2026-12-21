#include "Shader.h"
#include <iostream>

Shader::Shader(GLuint programID) :
	programID(programID),
	uniforms()
{
}

Shader::Shader(Shader&& other) noexcept :
	programID(other.programID),
	uniforms(std::move(other.uniforms))
{
	other.programID = 0;
}

Shader& Shader::operator=(Shader&& other)
{
	if (this == &other) return *this;

	programID = other.programID;
	uniforms = std::move(other.uniforms);

	other.programID = 0;

	return *this;
}

Shader::~Shader() {
	glDeleteProgram(programID);
}

void Shader::bind() {
	glUseProgram(programID);
}

void Shader::unbind() {
	glUseProgram(0);
}

void Shader::setUniform(const std::string& name, const glm::mat4& matrix) {
	GLint location = getOrQueryUniformLocation(name);
	glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::setUniform(const std::string& name, const glm::vec3& vec3) {
	GLint location = getOrQueryUniformLocation(name);
	glUniform3fv(location, 1, glm::value_ptr(vec3));
}

void Shader::setUniformTexture(const std::string& name, GLuint textureID) {
	GLint location = getOrQueryUniformLocation(name);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textureID);
	glUniform1ui(location, 0);
}

GLint Shader::getOrQueryUniformLocation(const std::string& name) {
	std::map<std::string, GLint>::iterator uniformEntry = uniforms.find(name);

	if (uniformEntry == uniforms.end()) {
		GLint location = glGetUniformLocation(programID, name.c_str());

		if (location == -1) {
			std::cerr << "uniform '" << name << "' not found" << std::endl;
		}

		uniforms[name] = location;

		return location;
	}

	return (*uniformEntry).second;
}
