#ifndef VILLAGER_SELECTION_SYSTEM_H
#define VILLAGER_SELECTION_SYSTEM_H

#include "VillagerPool.h"
#include "World.h"
#include "Camera.h"
#include "InputState.h"
#include <memory>
#include "Vao.h"
#include "Shader.h"

class VillagerSelectionSystem {
	public:

		VillagerSelectionSystem(VillagerPool& villagerPool, World& world, const Camera& camera);

		void handleInput(const InputState& input);

		void render();

		bool isDragging();

	private:

		void handleMouseButton(const InputState& input);
		void handleMousePosition(const InputState& input);

		VillagerPool& villagerPool;
		World& world;
		const Camera& camera;

		bool leftButtonDown { false };
		bool dragging { false };

		glm::vec2 dragStartPos;
		glm::vec2 dragEndPos;
		glm::vec2 dragMidpoint;
		glm::vec2 dragSize;

		std::shared_ptr<Vao> dragBoxVao;
		std::shared_ptr<Shader> dragBoxShader;
};

#endif
