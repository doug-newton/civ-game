#ifndef MAIN_MENU_STATE_H
#define MAIN_MENU_STATE_H

#include "GameState.h"
#include "MainMenuMessage.h"
#include "Button.h"
#include <vector>
#include <glm/glm.hpp>
#include <memory>
#include "Shader.h"
#include "Panel.h"

class MainMenuState: public GameState {

	public:

		MainMenuState(Game *game);
		void loop() override;
		void windowSizeCallback(float width, float height);
		void clickCallback(float x, float y) override;
		void onMessage(MainMenuMessage message);
		void keyCallback(int key, int scanCode, int action, int mods) override;

	private:

		glm::mat4 projection;
		std::shared_ptr<Shader> buttonShader;
		std::shared_ptr<Shader> textShader;

		Panel panel1;
		Panel panel2;
		Panel panel3;

		std::vector<Button> buttons;

		Button* findClickedButton(float x, float y);

};

#endif
