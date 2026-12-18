#ifndef VILLAGER_SELECTION_SYSTEM_H
#define VILLAGER_SELECTION_SYSTEM_H

#include "Villager.h"
#include <vector>
#include "Vao.h"
#include "Shader.h"
#include <memory>
#include "InputState.h"

class VillagerSelectionSystem {
	public:
		void onClick(
			std::vector<Villager>& villagers,
			const InputState& input,
			glm::vec2 world_pos
		);

		void onMouseMove(glm::vec2 world_pos);

		void renderDragBox();

		bool isDragging();

	private:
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
