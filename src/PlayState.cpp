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

void PlayState::loop(float delta) {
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

void PlayState::windowSizeCallback(float width, float height) {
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
	camera.windowSizeCallback(width, height);
}

void PlayState::keyCallback(int key, int scanCode, int action, int mods) {
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		setGameState(GameStateEnum::MAIN_MENU_STATE);
	}

	camera.keyCallback(key, scanCode, action, mods);
}

void PlayState::scrollCallback(double xOffset, double yOffset) {
	camera.scrollCallback(xOffset, yOffset);
}

void PlayState::cursorPosCallback(double x, double y) {
	camera.cursorPosCallback(x, y);

	float fx = static_cast<float>(x);
	float fy = static_cast<float>(y);

	glm::vec2 world_click = getWorldPosition(fx, fy);

	villagerSelectionSystem.onMouseMove(world_click.x, world_click.y);
}

void PlayState::clickCallback(int button, int action, int mods, float x, float y) {
	glm::vec2 world_click = getWorldPosition(x, y);

	villagerSelectionSystem.onClick(
		villagerPool.getVillagers(),
		button, action, mods, world_click.x, world_click.y
	);

	villagerTargetingSystem.onClick(
		villagerPool.getVillagers(),
		button, action, mods, world_click.x, world_click.y
	);
}

glm::vec2 PlayState::getWorldPosition(float screenX, float screenY) {
	/*
	 * Convert the screen cursor position to NDC [-1, +1].
	 * Then, reverse the transformation from world to screen
	 * to get to the position in the world.
	 */
	glm::vec4 world_click(screenX, screenY, 0.0f, 1.0f);
	world_click = windowProjection * world_click;
	glm::mat4 worldToScreen = projection * camera.createViewMatrix();
	world_click = glm::inverse(worldToScreen) * world_click;

	return glm::vec2(world_click);
}
