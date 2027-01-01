#include "SelectionSystem.h"
#include "ResourceProvider.h"
#include "glad_and_glfw.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cstddef>
#include "ecs/EntityId.h"
#include "ecs/View.h"

SelectionSystem::SelectionSystem(World& world, const Camera& camera)
	:
		world(world),
		camera(camera)
{
}

void SelectionSystem::handleInput(const InputState& input) {
	handleMouseControls(input);
}

void SelectionSystem::handleMouseControls(const InputState& input) {
	glm::vec2 mouse_screen_pos = input.getMousePosition();
	glm::vec2 mouse_world_pos = camera.getWorldPosition(mouse_screen_pos);

	bool shiftPressed = input.keyIsDown(Keyboard::SHIFT);
	bool ctrlPressed = input.keyIsDown(Keyboard::CTRL);

	dragEndWorldPos = mouse_world_pos;

	if (input.mouseWasReleased(Mouse::LEFT)) {
		if (state == DragState::PRESSED) {
			applySelection(mouse_world_pos, mouse_world_pos, shiftPressed, ctrlPressed);
		}
		else if (state == DragState::DRAGGING) {
			applySelection(dragStartWorldPos, dragEndWorldPos, shiftPressed, ctrlPressed);
		}
	}

	if (!input.mouseIsDown(Mouse::LEFT)) {
		state = DragState::IDLE;
	}

	if (input.mouseIsDown(Mouse::LEFT)) {
		if (state == DragState::IDLE) {
			dragStartScreenPos = mouse_screen_pos;
			dragStartWorldPos = mouse_world_pos;
			state = DragState::PRESSED;
		}
	}

	if (state == DragState::PRESSED) {
		glm::vec2 difference = glm::abs(dragStartScreenPos - mouse_screen_pos);
		if (glm::max(difference.x, difference.y) > DRAG_THRESHHOLD) {
			state = DragState::DRAGGING;
		}
	}
}

void SelectionSystem::applySelection(glm::vec2 startPos, glm::vec2 endPos, bool shiftPressed, bool ctrlPressed) {
	float selection_left = glm::min(startPos.x, endPos.x);
	float selection_right = glm::max(startPos.x, endPos.x);
	float selection_top = glm::min(startPos.y, endPos.y);
	float selection_bottom = glm::max(startPos.y, endPos.y);

	ecs::View(world.selectors, world.transforms)
	.forEach([&](ecs::EntityId, Selector& selector, Transform& transform) {
		float entity_left = transform.position.x - transform.size.x/2;
		float entity_right = transform.position.x + transform.size.x/2;
		float entity_top = transform.position.y - transform.size.y/2;
		float entity_bottom = transform.position.y + transform.size.y/2;

		//	if no mods, then update to false (false && selected = false)
		//	if mods, then leave it unchanged (true && selected = selected)
		selector.selected = (shiftPressed || ctrlPressed) && selector.selected;

		if (selection_right < entity_left) return;
		if (selection_left > entity_right) return;
		if (selection_bottom < entity_top) return;
		if (selection_top > entity_bottom) return;

		//	if shift or no mods, then select
		//	if ctrl, then deselect
		selector.selected = !ctrlPressed;
	});
}

void SelectionSystem::render() {
	if (!isDragging()) {
		return;
	}

	if (dragBoxShader == nullptr) {
		dragBoxShader = ResourceProvider::getShaderManager().getShader("single-color");
	}
	if (dragBoxVao == nullptr) {
		dragBoxVao = ResourceProvider::getVaoManager().getVao(VaoPrimitive::PLAIN_QUAD);
	}

	glm::vec2 midpoint = (dragStartWorldPos + dragEndWorldPos) / 2.0f;
	glm::vec2 size = glm::abs(dragEndWorldPos - dragStartWorldPos);

	glm::mat4 model(1.0f);
	model = glm::translate(model, glm::vec3(midpoint, 0.0f));
	model = glm::scale(model, glm::abs(glm::vec3(size, 1.0f)));

	dragBoxShader->bind();
	dragBoxShader->setUniform("projection", camera.getProjectionMatrix());
	dragBoxShader->setUniform("view", camera.createViewMatrix());
	dragBoxShader->setUniform("model", model);
	dragBoxShader->setUniform("color", glm::vec3(1.0f, 1.0f, 1.0f));

	dragBoxVao->drawArraysLineLoop();
}

bool SelectionSystem::isDragging() {
	return state == DragState::DRAGGING;
}
