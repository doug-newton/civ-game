#ifndef SELECTION_SYSTEM_H
#define SELECTION_SYSTEM_H

#include "World.h"
#include "Camera.h"
#include "InputState.h"
#include <memory>
#include "Vao.h"
#include "Shader.h"

class SelectionSystem {
	public:

		SelectionSystem(World& world, const Camera& camera);

		void handleInput(const InputState& input);

		void render();

		bool isDragging();

	private:

		static constexpr float DRAG_THRESHHOLD { 3.0f };

		void handleMouseButton(const InputState& input);
		void handleMousePosition(const InputState& input);
		void applySelection(glm::vec2 selectionPos, glm::vec2 selectionSize, bool shiftClick, bool ctrlClick);

		World& world;
		const Camera& camera;

		bool dragging { false };

		glm::vec2 dragStartPos;
		glm::vec2 dragEndPos;
		glm::vec2 dragMidpoint;
		glm::vec2 dragSize;

		std::shared_ptr<Vao> dragBoxVao;
		std::shared_ptr<Shader> dragBoxShader;
};

#endif
