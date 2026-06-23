#include "GlobalsProvider.h"

ShaderManager *GlobalsProvider::shaderManager = nullptr;
VaoManager *GlobalsProvider::vaoManager = nullptr;
TextureManager *GlobalsProvider::textureManager = nullptr;

void GlobalsProvider::provideShaderManager(ShaderManager *shaderManager) {
	GlobalsProvider::shaderManager = shaderManager;
}

void GlobalsProvider::provideVaoManager(VaoManager *vaoManager) {
	GlobalsProvider::vaoManager = vaoManager;
}

void GlobalsProvider::provideTextureManager(TextureManager *textureManager) {
	GlobalsProvider::textureManager = textureManager;
}

ShaderManager& GlobalsProvider::getShaderManager() {
	return *GlobalsProvider::shaderManager;
}

VaoManager& GlobalsProvider::getVaoManager() {
	return *GlobalsProvider::vaoManager;
}

TextureManager& GlobalsProvider::getTextureManager() {
	return *GlobalsProvider::textureManager;
}
