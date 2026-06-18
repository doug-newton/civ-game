#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H

#include "Texture.h"
#include <unordered_map>
#include <memory>
#include <string>

class TextureManager {
	public:
		std::shared_ptr<Texture> getTexture(const std::string& name);
	private:
		std::unordered_map<std::string, std::shared_ptr<Texture>> textures;
};

#endif
