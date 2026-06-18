#include "ResourceProvider.h"

ShaderManager *ResourceProvider::shaderManager = nullptr;
VaoManager *ResourceProvider::vaoManager = nullptr;
TextureManager *ResourceProvider::textureManager = nullptr;

void ResourceProvider::provideShaderManager(ShaderManager *shaderManager) {
	ResourceProvider::shaderManager = shaderManager;
}

void ResourceProvider::provideVaoManager(VaoManager *vaoManager) {
	ResourceProvider::vaoManager = vaoManager;
}

void ResourceProvider::provideTextureManager(TextureManager *textureManager) {
	ResourceProvider::textureManager = textureManager;
}

ShaderManager& ResourceProvider::getShaderManager() {
	return *ResourceProvider::shaderManager;
}

VaoManager& ResourceProvider::getVaoManager() {
	return *ResourceProvider::vaoManager;
}

TextureManager& ResourceProvider::getTextureManager() {
	return *ResourceProvider::textureManager;
}
