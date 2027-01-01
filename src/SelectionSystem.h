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

		enum class DragState { IDLE, PRESSED, DRAGGING };
		DragState state { DragState::IDLE };

		void handleMouseControls(const InputState& input);
		void applySelection(glm::vec2 startPos, glm::vec2 endPos, bool shiftPressed, bool ctrlPressed);

		World& world;
		const Camera& camera;

		glm::vec2 dragStartScreenPos;
		glm::vec2 dragStartWorldPos;
		glm::vec2 dragEndWorldPos;

		std::shared_ptr<Vao> dragBoxVao;
		std::shared_ptr<Shader> dragBoxShader;
};

#endif
