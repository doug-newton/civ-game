#include "PlayState.h"
#include "glad_and_glfw.h"
#include "ShaderFactory.h"
#include "VaoFactory.h"
#include "ResourceProvider.h"

PlayState::PlayState(Game *game)
	:
		GameState(game),
		projection(1.0f),
		villagerPool(1)
{
}

void PlayState::handleInput(const InputState& input) {
	camera.handleInput(input);
	handleWindowResize(input);
	handleKeyboard(input);
	handleMouseButton(input);
	handleMousePosition(input);
}

void PlayState::frameUpdate(float delta) {
	camera.setLocked(villagerSelectionSystem.isDragging());
	camera.frameUpdate(delta);
	villagerRenderingSystem.frameUpdate(delta);
}

void PlayState::fixedUpdate(float fixedDelta) {
	villagerMovementSystem.updatePositions(villagerPool.getVillagers(), fixedDelta);
}

void PlayState::render() {
	if (textureShader == nullptr) {
		textureShader = ResourceProvider::getShaderManager().getShader("texture");
	}
	if (dragBoxShader == nullptr) {
		dragBoxShader = ResourceProvider::getShaderManager().getShader("single-color");
	}
	if (villagerShader == nullptr) {
		villagerShader = ResourceProvider::getShaderManager().getShader("villager");
	}

	glm::mat4 view = camera.createViewMatrix();

	textureShader->bind();
	textureShader->setUniform("projection", projection);
	textureShader->setUniform("view", view);

	villagerShader->bind();
	villagerShader->setUniform("projection", projection);
	villagerShader->setUniform("view", view);

	villagerRenderingSystem.renderVillagers(villagerPool.getVillagers());

	dragBoxShader->bind();
	dragBoxShader->setUniform("projection", projection);
	dragBoxShader->setUniform("view", view);

	villagerSelectionSystem.renderDragBox();
}

void PlayState::handleWindowResize(const InputState& input) {
	if (!input.windowWasResized()) {
		return;
	}

	updateWindowSize(input.getWindowSize());
}

void PlayState::updateWindowSize(glm::vec2 windowSize) {
	projection = glm::ortho(
		-windowSize.x/2,  windowSize.x/2,
		 windowSize.y/2, -windowSize.y/2,
		-1.0f, 1.0f
	);
	windowProjection = glm::ortho(
		 0.0f, windowSize.x,
		 windowSize.y, 0.0f,
		-1.0f, 1.0f
	);

	camera.updateWindowSize(windowSize);
}

void PlayState::handleKeyboard(const InputState& input) {
	if (input.keyWasPressed(Keyboard::ESCAPE)) {
		setGameState(GameStateEnum::MAIN_MENU_STATE);
	}
}

void PlayState::handleMousePosition(const InputState& input) {
	if (input.mouseWasMoved()) {
		glm::vec2 screenPos = input.getMousePosition();
		glm::vec2 world_pos = getWorldPosition(screenPos.x, screenPos.y);
		villagerSelectionSystem.onMouseMove(world_pos);
	}
}

void PlayState::handleMouseButton(const InputState& input) {
	glm::vec2 mousePos = input.getMousePosition();

	glm::vec2 world_pos = getWorldPosition(mousePos.x, mousePos.y);

	villagerSelectionSystem.onClick(
		villagerPool.getVillagers(), input, world_pos
	);

	villagerTargetingSystem.onClick(
		villagerPool.getVillagers(), input, world_pos
	);
}

glm::vec2 PlayState::getWorldPosition(float screenX, float screenY) {
	/*
	 * Convert the screen cursor position to NDC [-1, +1].
	 * Then, reverse the transformation from world to screen
	 * to get to the position in the world.
	 */
	glm::vec4 world_pos(screenX, screenY, 0.0f, 1.0f);
	world_pos = windowProjection * world_pos;
	glm::mat4 worldToScreen = projection * camera.createViewMatrix();
	world_pos = glm::inverse(worldToScreen) * world_pos;

	return glm::vec2(world_pos);
}
