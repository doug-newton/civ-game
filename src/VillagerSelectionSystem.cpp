#include "VillagerSelectionSystem.h"
#include "ResourceProvider.h"
#include "glad_and_glfw.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cstddef>

VillagerSelectionSystem::VillagerSelectionSystem(VillagerPool& villagerPool, World& world, const Camera& camera)
	:
		villagerPool(villagerPool),
		world(world),
		camera(camera)
{
}

void VillagerSelectionSystem::handleInput(const InputState& input) {
	handleMouseButton(input);
	handleMousePosition(input);
}

void VillagerSelectionSystem::handleMouseButton(const InputState& input) {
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
			float left;
			float right;
			float top;
			float bottom;

			float drag_left = dragMidpoint.x - dragSize.x/2;
			float drag_right = dragMidpoint.x + dragSize.x/2;
			float drag_top = dragMidpoint.y - dragSize.y/2;
			float drag_bottom = dragMidpoint.y + dragSize.y/2;

			for (std::size_t i = 0; i < world.selectors.size(); ++ i) {
				Selector *selector = world.selectors.componentAt(i);

				ecs::EntityId owner = world.selectors.ownerAt(i);
				Transform *transform = world.transforms.get(owner);

				if (transform == nullptr) {
					continue;
				}

				left = transform->position.x - transform->size.x/2;
				right = transform->position.x + transform->size.x/2;
				top = transform->position.y - transform->size.y/2;
				bottom = transform->position.y + transform->size.y/2;

				//	if no mods, then update to false (false && selected = false)
				//	if mods, then leave it unchanged (true && selected = selected)
				selector->selected = (shiftClick || ctrlClick) && selector->selected;

				if (drag_right < left) continue;
				if (drag_left > right) continue;
				if (drag_bottom < top) continue;
				if (drag_top > bottom) continue;

				//	if shift or no mods, then select
				//	if ctrl, then deselect
				selector->selected = !ctrlClick;
			}
		}
		else {
			float left;
			float right;
			float top;
			float bottom;

			for (std::size_t i = 0; i < world.selectors.size(); ++ i) {
				Selector *selector = world.selectors.componentAt(i);

				ecs::EntityId owner = world.selectors.ownerAt(i);
				Transform *transform = world.transforms.get(owner);

				if (transform == nullptr) {
					continue;
				}

				left = transform->position.x - transform->size.x/2;
				right = transform->position.x + transform->size.x/2;
				top = transform->position.y - transform->size.y/2;
				bottom = transform->position.y + transform->size.y/2;

				//	if no mods, then update to false (false && selected = false)
				//	if mods, then leave it unchanged (true && selected = selected)
				selector->selected = (shiftClick || ctrlClick) && selector->selected;

				if (world_pos.x < left) continue;
				if (world_pos.x > right) continue;
				if (world_pos.y < top) continue;
				if (world_pos.y > bottom) continue;

				//	if shift or no mods, then select
				//	if ctrl, then deselect
				selector->selected = !ctrlClick;
			}
		}

		leftButtonDown = dragging = false;
	}
}

void VillagerSelectionSystem::handleMousePosition(const InputState& input) {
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

void VillagerSelectionSystem::render() {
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

bool VillagerSelectionSystem::isDragging() {
	return dragging;
}
