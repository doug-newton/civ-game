#ifndef INPUT_STATE_H
#define INPUT_STATE_H

#include <bitset>
#include <cstdint>
#include <cstddef>

enum class Mouse : std::uint8_t {
	LEFT, RIGHT, MIDDLE,
	COUNT
};

enum class Keyboard: std::uint8_t {
	W, A, S, D,
	LEFT, RIGHT, UP, DOWN,
	ESCAPE,
	COUNT
};

struct InputState {

	std::bitset<std::size_t(Mouse::COUNT)>
		mouseState,
		mouseDown,
		mouseReleased
		;

	std::bitset<std::size_t(Keyboard::COUNT)>
		keyDown,
		keyPressed,
		keyReleased
		;

	bool keyIsDown(Keyboard key) const;
	bool keyWasPressed(Keyboard key) const;
	bool keyWasReleased(Keyboard key) const;

};

#endif

