#ifndef VILLAGER_RENDERING_SYSTEM_H
#define VILLAGER_RENDERING_SYSTEM_H

#include "VillagerPool.h"
#include "World.h"
#include "Camera.h"
#include "Shader.h"
#include "Vao.h"
#include "Texture.h"
#include <vector>
#include <glm/glm.hpp>
#include <memory>

class VillagerRenderingSystem {

	public:

		VillagerRenderingSystem(VillagerPool& villagerPool, World& world, const Camera& camera);

		void frameUpdate(float delta);
		void render();

	private:

		VillagerPool& villagerPool;
		World& world;
		const Camera& camera;

		void init();
		bool isInit { false };

		std::shared_ptr<Shader> shader;
		Vao spritesheetVao;
		std::shared_ptr<Texture> spritesheet;

		GLuint spritesheetID { 0 };

		float frameTickRate { 0.1f };
		float frameTick { 0.0f };

		Vao createSpritesheetVao();
		GLuint instanceBufferID;
};

//	data for the instanced VBO

struct VillagerInstanceData {
	GLfloat x;
	GLfloat y;
	GLfloat w;
	GLfloat h;
	GLuint spriteIndex;
};

#endif
