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
	projection = glm::ortho(
		-320.0f,  320.0f,
		 240.0f, -240.0f,
		-1.0f, 1.0f
	);

	windowProjection = glm::ortho(
		 0.0f, 640.0f,
		 480.0f, 0.0f,
		-1.0f, 1.0f
	);
}

void PlayState::update(float delta, const InputState& input) {
	handleInput(input);

	if (textureShader == nullptr) {
		textureShader = ResourceProvider::getShaderManager().getShader("texture");
	}
	if (dragBoxShader == nullptr) {
		dragBoxShader = ResourceProvider::getShaderManager().getShader("single-color");
	}
	if (villagerShader == nullptr) {
		villagerShader = ResourceProvider::getShaderManager().getShader("villager");
	}

	villagerMovementSystem.updatePositions(villagerPool.getVillagers(), delta);

	camera.update(delta);

	glm::mat4 view = camera.createViewMatrix();

	textureShader->bind();
	textureShader->setUniform("projection", projection);
	textureShader->setUniform("view", view);

	villagerShader->bind();
	villagerShader->setUniform("projection", projection);
	villagerShader->setUniform("view", view);

	villagerRenderingSystem.renderVillagers(villagerPool.getVillagers(), delta);

	dragBoxShader->bind();
	dragBoxShader->setUniform("projection", projection);
	dragBoxShader->setUniform("view", view);

	villagerSelectionSystem.renderDragBox();

	camera.setLocked(villagerSelectionSystem.isDragging());
}

void PlayState::handleInput(const InputState& input) {
	handleWindowResize(input);
	handleKeyboard(input);
	handleMouseButton(input);
	handleMouseWheel(input);
	handleMousePosition(input);
}

void PlayState::handleWindowResize(const InputState& input) {
	if (!input.windowWasResized()) {
		return;
	}

	Vec2 windowSize = input.getWindowSize();
	float width = windowSize.x;
	float height = windowSize.y;

	projection = glm::ortho(
		-width/2,   width/2,
		 height/2, -height/2,
		-1.0f, 1.0f
	);
	windowProjection = glm::ortho(
		 0.0f, width,
		 height, 0.0f,
		-1.0f, 1.0f
	);

	camera.handleWindowResize(input);
}

void PlayState::handleKeyboard(const InputState& input) {
	if (input.keyWasPressed(Keyboard::ESCAPE)) {
		setGameState(GameStateEnum::MAIN_MENU_STATE);
	}

	camera.handleKeyboard(input);
}

void PlayState::handleMouseWheel(const InputState& input) {
	camera.handleMouseWheel(input);
}

void PlayState::handleMousePosition(const InputState& input) {
	camera.handleMousePosition(input);

	if (input.mouseWasMoved()) {
		Vec2 screenPos = input.getMousePosition();
		glm::vec2 world_pos = getWorldPosition(screenPos.x, screenPos.y);
		villagerSelectionSystem.onMouseMove(world_pos);
	}
}

void PlayState::handleMouseButton(const InputState& input) {
	Vec2 mousePos = input.getMousePosition();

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
