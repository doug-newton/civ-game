#ifndef RESOURCE_PROVIDER_H
#define RESOURCE_PROVIDER_H

#include <unordered_map>
#include <memory>
#include "ShaderManager.h"
#include "VaoManager.h"
#include "TextureManager.h"

class ResourceProvider {

	public:

		static void provideShaderManager(ShaderManager *shaderManager);
		static void provideVaoManager(VaoManager *vaoManager);
		static void provideTextureManager(TextureManager *textureManager);

		static ShaderManager& getShaderManager();
		static VaoManager& getVaoManager();
		static TextureManager& getTextureManager();

	private:

		static ShaderManager *shaderManager;
		static VaoManager *vaoManager;
		static TextureManager *textureManager;
};

#endif
