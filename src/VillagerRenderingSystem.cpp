#include "VillagerRenderingSystem.h"
#include "ResourceProvider.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void VillagerRenderingSystem::renderVillagers(std::vector<Villager>& villagers) {
	if (shader == nullptr) {
		shader = ResourceProvider::getShaderManager().getShader("texture");
	}
	if (vao == nullptr) {
		vao = ResourceProvider::getVaoManager().getVao(VaoPrimitive::TEXTURED_QUAD);
	}
	if (texture == nullptr) {
		texture = ResourceProvider::getTextureManager().loadFromFile("villager");
	}

	for (Villager& villager: villagers) {

		glm::mat4 model(1.0f);
		model = glm::translate(model, villager.position);
		model = glm::scale(model, villager.size);

		shader->bind();
		shader->setUniform("model", model);
		shader->setUniformTexture("textureUnit", texture->getID());

		vao->drawElements();
	}
}
