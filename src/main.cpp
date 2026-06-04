#include "WindowContext.h"

int main(int argc, char **argv) {
	WindowContext::setArgs("Civ Game", 960, 720);

	WindowContext& instance = WindowContext::getInstance();
	instance.run();

	return 0;
}

