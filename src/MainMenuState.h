#ifndef MAIN_MENU_STATE_H
#define MAIN_MENU_STATE_H

#include "GameState.h"
#include "MainMenuMessage.h"
#include "Button.h"
#include <vector>

class MainMenuState: public GameState {

	public:

		MainMenuState(Game *game);
		void loop() override;
		void clickCallback(float x, float y);
		void onMessage(MainMenuMessage message);

	private:

		std::vector<Button> buttons;

		Button* findClickedButton(float x, float y);

};

#endif
