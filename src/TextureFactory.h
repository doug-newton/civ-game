#ifndef TEXTURE_FACTORY_H
#define TEXTURE_FACTORY_H

#include "Texture.h"
#include <string>

class TextureFactory {
	public:
		//	loads texture from a file named /res/textures/[name].png
		static Texture loadFromFile(const std::string& name);

		static Texture loadFont();
};

#endif
