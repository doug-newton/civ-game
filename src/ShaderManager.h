#ifndef SHADER_MANAGER_H
#define SHADER_MANAGER_H

#include <unordered_map>
#include <memory>
#include <string>
#include "Shader.h"
#include "ShaderFactory.h"

class ShaderManager {
	public:
		std::shared_ptr<Shader> getShader(const std::string& name);
	private:
		std::unordered_map<std::string, std::shared_ptr<Shader>> shaders;
};

#endif
