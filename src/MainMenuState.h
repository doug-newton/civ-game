#ifndef MAIN_MENU_STATE_H
#define MAIN_MENU_STATE_H

#include "GameState.h"
#include "MainMenuMessage.h"
#include "Button.h"
#include <vector>
#include <glm/glm.hpp>
#include <memory>
#include "Shader.h"
#include "Text.h"

class MainMenuState: public GameState {

	public:

		MainMenuState(Game *game);
		void loop() override;
		void windowSizeCallback(float width, float height);
		void clickCallback(float x, float y) override;
		void onMessage(MainMenuMessage message);

	private:

		std::shared_ptr<Shader> shader;
		glm::mat4 projection;

		std::vector<Button> buttons;

		Button* findClickedButton(float x, float y);

		Text text;

};

#endif
