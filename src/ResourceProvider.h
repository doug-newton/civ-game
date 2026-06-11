#ifndef RESOURCE_PROVIDER_H
#define RESOURCE_PROVIDER_H

#include <unordered_map>
#include <memory>
#include "ShaderManager.h"
#include "VaoManager.h"

class ResourceProvider {

	public:

		static void provideShaderManager(ShaderManager *shaderManager);
		static void provideVaoManager(VaoManager *vaoManager);

		static ShaderManager& getShaderManager();
		static VaoManager& getVaoManager();

	private:

		static ShaderManager *shaderManager;
		static VaoManager *vaoManager;
};

#endif
