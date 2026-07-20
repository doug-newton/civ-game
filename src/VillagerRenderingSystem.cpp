#include "VillagerRenderingSystem.h"
#include "ResourceProvider.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void VillagerRenderingSystem::renderVillagers(std::vector<Villager>& villagers) {
	if (!isInit) {
		init();
	}

	for (Villager& villager: villagers) {

		glm::mat4 model(1.0f);
		model = glm::translate(model, villager.position);
		model = glm::scale(model, villager.size);

		shader->bind();
		shader->setUniform("model", model);

		GLuint spriteID =
			villager.selected * selectedSpriteID
			+
			!villager.selected * unselectedSpriteID;

		shader->setUniformTexture("textureUnit", spriteID);

		vao->drawElements();
	}
}

void VillagerRenderingSystem::init() {
	shader = ResourceProvider::getShaderManager().getShader("texture");
	vao = ResourceProvider::getVaoManager().getVao(VaoPrimitive::TEXTURED_QUAD);
	villagerSprite = ResourceProvider::getTextureManager().loadFromFile("villager");
	selectedVillagerSprite = ResourceProvider::getTextureManager().loadFromFile("selected-villager");

	unselectedSpriteID = villagerSprite->getID();
	selectedSpriteID = selectedVillagerSprite->getID();

	isInit = true;
}
