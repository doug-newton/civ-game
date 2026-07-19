#ifndef VILLAGER_RENDERING_SYSTEM_H
#define VILLAGER_RENDERING_SYSTEM_H

#include "Villager.h"
#include "Shader.h"
#include "Vao.h"
#include "Texture.h"
#include <vector>
#include <glm/glm.hpp>
#include <memory>

class VillagerRenderingSystem {
	public:
		void renderVillagers(std::vector<Villager>& villagers);

	private:
		std::shared_ptr<Shader> shader;
		std::shared_ptr<Texture> texture;
		std::shared_ptr<Vao> vao;
};

#endif
