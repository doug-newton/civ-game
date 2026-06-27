#include "PlayState.h"
#include "glad_and_glfw.h"
#include "ShaderFactory.h"
#include "VaoFactory.h"

PlayState::PlayState(Game *game)
	:
		GameState(game),
		projection(1.0f),
		model(1.0f)
{
	model = glm::translate(model, glm::vec3(0.19f, 0.10f, 0.00f));
}

void PlayState::loop() {
	if (shader == nullptr) {
		shader = ResourceProvider::getShaderManager().getShader("texture");
	}
	if (vao == nullptr) {
		vao = ResourceProvider::getVaoManager().getVao(VaoPrimitive::TEXTURED_QUAD);
	}
	if (texture == nullptr) {
		texture = ResourceProvider::getTextureManager().loadFromFile("test");
	}

	camera.update();

	shader->bind();
	shader->setUniform("projection", projection);
	shader->setUniform("model", model);
	shader->setUniformTexture("textureUnit", texture->getID());

	glm::mat4 view = camera.createViewMatrix();
	shader->setUniform("view", view);

	vao->drawElements();
}

void PlayState::windowSizeCallback(float width, float height) {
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
