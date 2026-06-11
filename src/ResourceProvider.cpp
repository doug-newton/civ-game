#include "ResourceProvider.h"

ShaderManager *ResourceProvider::shaderManager = nullptr;
VaoManager *ResourceProvider::vaoManager = nullptr;

void ResourceProvider::provideShaderManager(ShaderManager *shaderManager) {
	ResourceProvider::shaderManager = shaderManager;
}

void ResourceProvider::provideVaoManager(VaoManager *vaoManager) {
	ResourceProvider::vaoManager = vaoManager;
}

ShaderManager& ResourceProvider::getShaderManager() {
	return *ResourceProvider::shaderManager;
}

VaoManager& ResourceProvider::getVaoManager() {
	return *ResourceProvider::vaoManager;
}
