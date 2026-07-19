#include "PlayState.h"
#include "glad_and_glfw.h"
#include "ShaderFactory.h"
#include "VaoFactory.h"
#include "ResourceProvider.h"

PlayState::PlayState(Game *game)
	:
		GameState(game),
		projection(1.0f),
		villagerPool(10)
{
	projection = glm::ortho(
		-320.0f,  320.0f,
		 240.0f, -240.0f,
		-1.0f, 1.0f
	);
}

void PlayState::loop() {
	if (shader == nullptr) {
		shader = ResourceProvider::getShaderManager().getShader("texture");
	}

	camera.update();

	shader->bind();
	shader->setUniform("projection", projection);

	glm::mat4 view = camera.createViewMatrix();
	shader->setUniform("view", view);

	villagerRenderingSystem.renderVillagers(villagerPool.getVillagers());
}

void PlayState::windowSizeCallback(float width, float height) {
	projection = glm::ortho(
		-width/2,   width/2,
		 height/2, -height/2,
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
}
