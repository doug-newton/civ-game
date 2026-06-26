#include "TextureManager.h"
#include "TextureFactory.h"

std::shared_ptr<Texture> TextureManager::getTexture(const std::string& name) {
	auto result = fileLoadedTextures.find(name);

	if (result == fileLoadedTextures.end()) {
		fileLoadedTextures[name] = std::make_shared<Texture>(TextureFactory::loadFromFile(name));
	}

	return fileLoadedTextures[name];
}

std::shared_ptr<Texture> TextureManager::getTextureFromFunction(Texture (*function)()) {

	auto result = functionLoadedTextures.find(function);

	if (result == functionLoadedTextures.end()) {
		functionLoadedTextures[function] = std::make_shared<Texture>(function());
	}

	return functionLoadedTextures[function];
}
