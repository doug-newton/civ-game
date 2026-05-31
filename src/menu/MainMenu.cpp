#include "MainMenu.h"
#include <iostream>

MainMenu::MainMenu() :
	shader(0),
	buttonVAO{},
	messageQueue(),
	running(true)
{
	shader = createProgram();
	buttonVAO = createSquareVao();
}

MainMenu::~MainMenu() {
	glDeleteVertexArrays(1, &buttonVAO.vaoID);
	glDeleteBuffers(buttonVAO.numBuffers, buttonVAO.bufferIDs);
	glDeleteProgram(shader);
}

void MainMenu::render() {
	glUseProgram(shader);
	glBindVertexArray(buttonVAO.vaoID);
	glDrawElements(GL_TRIANGLES, buttonVAO.numElements, GL_UNSIGNED_INT, (GLvoid*)(0));
}

void MainMenu::onClick(double x, double y) {
	running = false;
}

bool MainMenu::isRunning() {
	return running;
}
