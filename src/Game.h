#ifndef GAME_H
#define GAME_H

#include <memory>
#include <glm/glm.hpp>

#include "IWindowListener.h"
#include "Window.h"
#include "Shader.h"
#include "Vao.h"

class Game: public IWindowListener {

	public:

		Game();
		~Game();

		void run();

		virtual void keyCallback(int key, int scanCode, int action, int mods);

	private:

		Window window;

		std::unique_ptr<Shader> program;
		std::unique_ptr<Vao> vao;
		glm::mat4 model;

};

#endif
