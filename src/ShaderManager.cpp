#include "ShaderManager.h"

std::shared_ptr<Shader> ShaderManager::getShader(const std::string& name) {
	auto result = shaders.find(name);

	if (result == shaders.end()) {
		shaders[name] = std::make_shared<Shader>(ShaderFactory::loadFromFiles(name));
	}

	return shaders[name];
}
