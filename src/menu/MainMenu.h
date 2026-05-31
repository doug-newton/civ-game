#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include "vao.h"
#include "shaders.h"
#include "MessageQueue.h"

class MainMenu {

public:
		//	initialise shader, vao, buttons
		MainMenu();

		//	free shader, vao
		~MainMenu();

		//	call render() on each button
		void render();

		void onClick(double x, double y);

		bool isRunning();

	private:
		GLuint shader;
		VertexArrayObject buttonVAO;
		MessageQueue messageQueue;
		bool running;
};

#endif
