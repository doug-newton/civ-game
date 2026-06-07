#ifndef MAIN_MENU_STATE_H
#define MAIN_MENU_STATE_H

#include "GameState.h"

class MainMenuState: public GameState {

	public:

		MainMenuState(Game *game);
		virtual ~MainMenuState();
		virtual void loop() override;
		virtual void keyCallback(int key, int scanCode, int action, int mods) override;

};

#endif
