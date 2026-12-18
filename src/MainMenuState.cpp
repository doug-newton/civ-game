#include "MainMenuState.h"
#include "glad_and_glfw.h"
#include "ResourceProvider.h"

MainMenuState::MainMenuState(Game *game)
	:
		GameState(game)
{
	buttons.reserve(10);

	Button startButton([this] {
		this->setGameState(GameStateEnum::PLAY_STATE);
	});
	startButton.setText("Start a New Game");
	startButton.setPosition(320.0f, 200.0f);
	startButton.setSize(320.0f, 60.0f);
	startButton.setColor(0.0f, 1.0f, 0.0f);

	Button quitButton([this] {
		this->quitGame();
	});
	quitButton.setText("Quit");
	quitButton.setPosition(320.0f, 280.0f);
	quitButton.setSize(320.0f, 60.0f);
	quitButton.setColor(1.0f, 0.0f, 0.0f);

	buttons.push_back(std::move(startButton));
	buttons.push_back(std::move(quitButton));

	projection = glm::ortho(
		 0.0f, 640.0f,
		 480.0f, 0.0f,
		-1.0f, 1.0f
	);
}

void MainMenuState::update(float delta, const InputState& input) {
	handleInput(input);

	if (buttonShader == nullptr) {
		buttonShader = ResourceProvider::getShaderManager().getShader("single-color");
	}
	buttonShader->bind();
	buttonShader->setUniform("projection", projection);
	buttonShader->setUniform("view", glm::mat4(1.0f));

	if (textShader == nullptr) {
		textShader = ResourceProvider::getShaderManager().getShader("text");
	}
	textShader->bind();
	textShader->setUniform("projection", projection);
	textShader->setUniform("view", glm::mat4(1.0f));

	for (auto it = buttons.begin(); it != buttons.end(); ++it) {
		(*it).render();
	}
}

void MainMenuState::handleInput(const InputState& input) {
	handleWindowResize(input);
	handleMouseButton(input);
}

void MainMenuState::handleWindowResize(const InputState& input) {
	if (!input.windowWasResized()) {
		return;
	}

	Vec2 windowSize = input.getWindowSize();

	float width = windowSize.x;
	float height = windowSize.y;

	projection = glm::ortho(
		 0.0f, width,
		 height, 0.0f,
		-1.0f, 1.0f
	);
}

void MainMenuState::handleMouseButton(const InputState& input) {
	if (!input.mouseWasPressed(Mouse::LEFT)) {
		return;
	}

	Vec2 mousePos = input.getMousePosition();

	Button *clickedButton = findClickedButton(mousePos.x, mousePos.y);

	if (clickedButton != nullptr) {
		clickedButton->onClick();
	}
}

Button* MainMenuState::findClickedButton(float x, float y) {
	float top, right, bottom, left;

	for (auto it = buttons.begin(); it != buttons.end(); ++it) {
		(*it).getAABB(&top, &right, &bottom, &left);

		if (x > right) {
			continue;
		}
		if (x < left) {
			continue;
		}
		if (y > top) {
			continue;
		}
		if (y < bottom) {
			continue;
		}

		return &(*it);
	}

	return nullptr;
}
