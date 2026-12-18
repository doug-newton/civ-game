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

		void update(float delta, const InputState& input) override;
		void handleInput(const InputState& input);

		void handleWindowResize(const InputState& input);
		void updateWindowSize(glm::vec2 windowSize) override;
		void handleMouseButton(const InputState& input);

	private:

		glm::mat4 projection;
		std::shared_ptr<Shader> buttonShader;
		std::shared_ptr<Shader> textShader;

		std::vector<Button> buttons;

		Button* findClickedButton(float x, float y);

};

#endif
