#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include "glad_and_glfw.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <map>

class Shader {
	public:
		Shader(GLuint programID);

		Shader(Shader&& other) noexcept;
		Shader& operator=(Shader&& other);

		Shader(const Shader& other) = delete;
		Shader& operator=(const Shader& other) = delete;

		~Shader();

		void bind();
		void unbind();

		void setUniform(const std::string& name, const glm::mat4& matrix);
		void setUniform(const std::string& name, const glm::vec3& vec3);
		void setUniformTexture(const std::string& name, GLuint textureID);

	private:
		GLuint programID;
		std::map<std::string, GLint> uniforms;

		GLint getOrQueryUniformLocation(const std::string& name);
};

#endif
