#include "VillagerSelectionSystem.h"
#include "ResourceProvider.h"
#include "glad_and_glfw.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void VillagerSelectionSystem::onClick(
		std::vector<Villager>& villagers,
		int button,
		int action,
		int mods,
		float x,
		float y
) {
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
		leftButtonDown = true;
		dragStartPos.x = dragEndPos.x = x;
		dragStartPos.y = dragEndPos.y = y;
	}

	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {

		bool shiftClick = (mods & GLFW_MOD_SHIFT) == GLFW_MOD_SHIFT;
		bool ctrlClick = (mods & GLFW_MOD_CONTROL) == GLFW_MOD_CONTROL;

		if (dragging) {
			float left;
			float right;
			float top;
			float bottom;

			float drag_left = dragMidpoint.x - dragSize.x/2;
			float drag_right = dragMidpoint.x + dragSize.x/2;
			float drag_top = dragMidpoint.y - dragSize.y/2;
			float drag_bottom = dragMidpoint.y + dragSize.y/2;

			for (Villager& villager: villagers) {
				left = villager.position.x - villager.size.x/2;
				right = villager.position.x + villager.size.x/2;
				top = villager.position.y - villager.size.y/2;
				bottom = villager.position.y + villager.size.y/2;

				//	if no mods, then update to false (false && selected = false)
				//	if mods, then leave it unchanged (true && selected = selected)
				villager.selected = (shiftClick || ctrlClick) && villager.selected;

				if (drag_right < left) continue;
				if (drag_left > right) continue;
				if (drag_bottom < top) continue;
				if (drag_top > bottom) continue;

				//	if shift or no mods, then select
				//	if ctrl, then deselect
				villager.selected = !ctrlClick;
			}
		}
		else {
			float left;
			float right;
			float top;
			float bottom;

			for (Villager& villager: villagers) {
				left = villager.position.x - villager.size.x/2;
				right = villager.position.x + villager.size.x/2;
				top = villager.position.y - villager.size.y/2;
				bottom = villager.position.y + villager.size.y/2;

				//	if no mods, then update to false (false && selected = false)
				//	if mods, then leave it unchanged (true && selected = selected)
				villager.selected = (shiftClick || ctrlClick) && villager.selected;

				if (x < left) continue;
				if (x > right) continue;
				if (y < top) continue;
				if (y > bottom) continue;

				//	if shift or no mods, then select
				//	if ctrl, then deselect
				villager.selected = !ctrlClick;
			}
		}

		leftButtonDown = dragging = false;
	}
}

void VillagerSelectionSystem::onMouseMove(float x, float y) {
	if (!leftButtonDown) {
		return;
	}

	dragEndPos.x = x;
	dragEndPos.y = y;

	float drag_min = 3.0f;

	glm::vec2 size = glm::abs(dragEndPos - dragStartPos);

	if (glm::max(size.x, size.y) > drag_min) {
		dragging = true;
		dragMidpoint = (dragStartPos + dragEndPos) / 2.0f;
		dragSize = glm::abs(dragEndPos - dragStartPos);
	}
}

void VillagerSelectionSystem::renderDragBox() {
	if (!dragging) {
		return;
	}

	if (dragBoxShader == nullptr) {
		dragBoxShader = ResourceProvider::getShaderManager().getShader("single-color");
	}
	if (dragBoxVao == nullptr) {
		dragBoxVao = ResourceProvider::getVaoManager().getVao(VaoPrimitive::PLAIN_QUAD);
	}

	glm::mat4 model(1.0f);
	model = glm::translate(model, glm::vec3(dragMidpoint, 0.0f));
	model = glm::scale(model, glm::abs(glm::vec3(dragSize, 1.0f)));

	dragBoxShader->bind();
	dragBoxShader->setUniform("model", model);
	dragBoxShader->setUniform("color", glm::vec3(1.0f, 1.0f, 1.0f));

	dragBoxVao->drawArraysLineLoop();
}

bool VillagerSelectionSystem::isDragging() {
	return dragging;
}
