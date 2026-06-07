#ifndef PLAY_STATE_H
#define PLAY_STATE_H

#include "GameState.h"

class PlayState : public GameState {

	public:

		PlayState(Game *game);
		virtual ~PlayState();
		virtual void loop() override;
		virtual void keyCallback(int key, int scanCode, int action, int mods) override;

};

#endif
