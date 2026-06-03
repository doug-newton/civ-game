#include "ShaderProgram.h"
#include <stdexcept>
#include <sstream>

ShaderProgram::ShaderProgram(const std::string& name) :
	programID(0),
	uniforms()
{
	programID = createProgram(name);
}

ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept :
	programID(other.programID),
	uniforms(std::move(uniforms))
{
	other.programID = 0;
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other)
{
	if (this == &other) return *this;

	programID = other.programID;
	uniforms = std::move(other.uniforms);

	other.programID = 0;

	return *this;
}

ShaderProgram::~ShaderProgram() {
	glDeleteProgram(programID);
}

void ShaderProgram::bind() {
	glUseProgram(programID);
}

void ShaderProgram::unbind() {
	glUseProgram(0);
}

void ShaderProgram::setUniform(const std::string& name, const glm::mat4& matrix) noexcept(false) {
	GLuint location = getOrQueryUniformLocation(name);
	glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

GLuint ShaderProgram::getOrQueryUniformLocation(const std::string& name) noexcept(false) {
	std::map<std::string, GLuint>::iterator uniformEntry = uniforms.find(name);

	if (uniformEntry == uniforms.end()) {
		GLuint location = glGetUniformLocation(programID, name.c_str());

		if (location == -1) {
			std::stringstream error;
			error << "unform not found: '" << name << "'";
			throw std::runtime_error(error.str());
		}

		uniforms[name] = location;

		return location;
	}

	return (*uniformEntry).second;
}
