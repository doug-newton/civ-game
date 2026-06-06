#ifndef SHADER_FACTORY_H
#define SHADER_FACTORY_H

#include <string>
#include "Shader.h"

class ShaderFactory {

	public:

		static Shader loadFromFiles(const std::string& stem) noexcept(false);

	private:

		static GLuint compileShader(GLenum type, const GLchar* source) noexcept(false);
		static void linkProgram(GLuint shaderProgramID) noexcept(false);

		static std::string makeVertexShaderPath(const std::string& stem);
		static std::string makeFragmentShaderPath(const std::string& stem);

};

#endif
