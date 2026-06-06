#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include "glad_and_glfw.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <map>

class ShaderProgram {
	public:
		ShaderProgram(GLuint programID);

		ShaderProgram(ShaderProgram&& other) noexcept;
		ShaderProgram& operator=(ShaderProgram&& other);

		ShaderProgram(const ShaderProgram& other) = delete;
		ShaderProgram& operator=(const ShaderProgram& other) = delete;

		~ShaderProgram();

		void bind();
		void unbind();

		void setUniform(const std::string& name, const glm::mat4& matrix) noexcept(false);

	private:
		GLuint programID;
		std::map<std::string, GLuint> uniforms;

		GLuint getOrQueryUniformLocation(const std::string& name) noexcept(false);
};

#endif
