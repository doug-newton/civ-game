#include "TextureManager.h"
#include "TextureFactory.h"

std::shared_ptr<Texture> TextureManager::getTexture(const std::string& name) {
	auto result = textures.find(name);

	if (result == textures.end()) {
		textures[name] = std::make_shared<Texture>(TextureFactory::loadFromFile(name));
	}

	return textures[name];
}
