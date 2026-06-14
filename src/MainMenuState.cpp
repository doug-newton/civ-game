#include "MainMenuState.h"
#include "glad_and_glfw.h"

MainMenuState::MainMenuState(Game *game)
	:
		GameState(game),
		buttons()
{
	buttons.reserve(10);

	Button startButton(this);
	startButton.setMessage(MainMenuMessage::START_GAME);
	startButton.setPosition(0.0, -0.30f);
	startButton.setSize(1.0f, 0.25f);
	startButton.setColor(0.0f, 1.0f, 0.0f);

	Button quitButton(this);
	quitButton.setMessage(MainMenuMessage::QUIT_GAME);
	startButton.setPosition(0.0, 0.30f);
	quitButton.setSize(1.0f, 0.25f);
	quitButton.setColor(1.0f, 0.0f, 0.0f);

	buttons.push_back(std::move(startButton));
	buttons.push_back(std::move(quitButton));
}

void MainMenuState::loop() {
	for (auto it = buttons.begin(); it != buttons.end(); ++it) {
		(*it).render();
	}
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
