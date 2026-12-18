#ifndef MAIN_MENU_STATE_H
#define MAIN_MENU_STATE_H

#include "GameState.h"
#include "Button.h"
#include <vector>
#include <glm/glm.hpp>
#include <memory>
#include "Shader.h"

class MainMenuState: public GameState {

	public:

		MainMenuState(Game *game);
		void loop(float delta) override;
		void windowSizeCallback(const InputState& input) override;
		void clickCallback(const InputState& input) override;

	private:

		glm::mat4 projection;
		std::shared_ptr<Shader> buttonShader;
		std::shared_ptr<Shader> textShader;

		std::vector<Button> buttons;

		Button* findClickedButton(float x, float y);

};

#endif
