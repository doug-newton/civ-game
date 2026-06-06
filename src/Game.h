#ifndef GAME_H
#define GAME_H

#include <memory>
#include <glm/glm.hpp>

#include "IContextHandler.h"
#include "WindowContext.h"
#include "ShaderProgram.h"
#include "VertexArrayObject.h"

class Game: public IContextHandler {

	public:

		Game();
		~Game();

		void run();

		virtual void keyCallback(int key, int scanCode, int action, int mods);

	private:

		WindowContext window;

		std::unique_ptr<ShaderProgram> program;
		std::unique_ptr<VertexArrayObject> vao;
		glm::mat4 model;

};

#endif
