#ifndef GAME_H
#define GAME_H

#include <memory>
#include <glm/glm.hpp>

#include "IContextHandler.h"
#include "WindowContext.h"
#include "Shader.h"
#include "Vao.h"

class Game: public IContextHandler {

	public:

		Game();
		~Game();

		void run();

		virtual void keyCallback(int key, int scanCode, int action, int mods);

	private:

		WindowContext window;

		std::unique_ptr<Shader> program;
		std::unique_ptr<Vao> vao;
		glm::mat4 model;

};

#endif
