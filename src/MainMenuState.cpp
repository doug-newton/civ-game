#include "MainMenuState.h"
#include "glad_and_glfw.h"
#include "ResourceProvider.h"

MainMenuState::MainMenuState(Game *game)
	:
		GameState(game)
{
	buttons.reserve(10);

	Button startButton(this);
	startButton.setMessage(MainMenuMessage::START_GAME);
	startButton.setPosition(320.0f, 200.0f);
	startButton.setSize(320.0f, 60.0f);
	startButton.setColor(0.0f, 1.0f, 0.0f);

	Button quitButton(this);
	quitButton.setMessage(MainMenuMessage::QUIT_GAME);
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

	startButtonText.setText("start");
	startButtonText.setCharHeight(40.0f);
	startButtonText.setPosition(320.0f, 200.0f);

	quitButtonText.setText("quit");
	quitButtonText.setCharHeight(40.0f);
	quitButtonText.setPosition(320.0f, 280.0f);
}

void MainMenuState::loop() {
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

	startButtonText.render();
	quitButtonText.render();
}

void MainMenuState::windowSizeCallback(float width, float height) {
	projection = glm::ortho(
		 0.0f, width,
		 height, 0.0f,
		-1.0f, 1.0f
	);
}

void MainMenuState::clickCallback(float x, float y) {
	Button *clickedButton = findClickedButton(x, y);

	if (clickedButton != nullptr) {
		clickedButton->onClick();
	}
}

void MainMenuState::onMessage(MainMenuMessage message) {
	switch (message) {
		case MainMenuMessage::START_GAME:
			setGameState(GameStateEnum::PLAY_STATE);
			break;
		case MainMenuMessage::QUIT_GAME:
			quitGame();
			break;
		case MainMenuMessage::NO_MESSAGE:
		default:
			break;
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
