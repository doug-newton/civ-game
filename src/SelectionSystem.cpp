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
	handleMouseButton(input);
	handleMousePosition(input);
}

void SelectionSystem::handleMouseButton(const InputState& input) {
	glm::vec2 world_pos = camera.getWorldPosition(input.getMousePosition());

	if (input.mouseWasPressed(Mouse::LEFT)) {
		leftButtonDown = true;
		dragStartPos.x = dragEndPos.x = world_pos.x;
		dragStartPos.y = dragEndPos.y = world_pos.y;
	}

	if (input.mouseWasReleased(Mouse::LEFT)) {

		bool shiftClick = input.keyIsDown(Keyboard::SHIFT);
		bool ctrlClick = input.keyIsDown(Keyboard::CTRL);

		if (dragging) {
			applySelection(dragMidpoint, dragSize, shiftClick, ctrlClick);
		}
		else {
			applySelection(world_pos, { 0.0f, 0.0f }, shiftClick, ctrlClick);
		}

		leftButtonDown = dragging = false;
	}
}

void SelectionSystem::handleMousePosition(const InputState& input) {
	if (!input.mouseWasMoved()) {
		return;
	}

	if (!leftButtonDown) {
		return;
	}

	glm::vec2 world_pos = camera.getWorldPosition(input.getMousePosition());

	dragEndPos.x = world_pos.x;
	dragEndPos.y = world_pos.y;

	float drag_min = 3.0f;

	glm::vec2 size = glm::abs(dragEndPos - dragStartPos);

	if (glm::max(size.x, size.y) > drag_min) {
		dragging = true;
		dragMidpoint = (dragStartPos + dragEndPos) / 2.0f;
		dragSize = glm::abs(dragEndPos - dragStartPos);
	}
}

void SelectionSystem::applySelection(glm::vec2 selectionPos, glm::vec2 selectionSize, bool shiftClick, bool ctrlClick) {
	float selection_left = selectionPos.x - selectionSize.x/2;
	float selection_right = selectionPos.x + selectionSize.x/2;
	float selection_top = selectionPos.y - selectionSize.y/2;
	float selection_bottom = selectionPos.y + selectionSize.y/2;

	ecs::View(world.selectors, world.transforms)
	.forEach([&](ecs::EntityId, Selector& selector, Transform& transform) {
		float entity_left = transform.position.x - transform.size.x/2;
		float entity_right = transform.position.x + transform.size.x/2;
		float entity_top = transform.position.y - transform.size.y/2;
		float entity_bottom = transform.position.y + transform.size.y/2;

		//	if no mods, then update to false (false && selected = false)
		//	if mods, then leave it unchanged (true && selected = selected)
		selector.selected = (shiftClick || ctrlClick) && selector.selected;

		if (selection_right < entity_left) return;
		if (selection_left > entity_right) return;
		if (selection_bottom < entity_top) return;
		if (selection_top > entity_bottom) return;

		//	if shift or no mods, then select
		//	if ctrl, then deselect
		selector.selected = !ctrlClick;
	});
}

void SelectionSystem::render() {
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
	dragBoxShader->setUniform("projection", camera.getProjectionMatrix());
	dragBoxShader->setUniform("view", camera.createViewMatrix());
	dragBoxShader->setUniform("model", model);
	dragBoxShader->setUniform("color", glm::vec3(1.0f, 1.0f, 1.0f));

	dragBoxVao->drawArraysLineLoop();
}

bool SelectionSystem::isDragging() {
	return dragging;
}
