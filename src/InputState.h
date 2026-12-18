#ifndef INPUT_STATE_H
#define INPUT_STATE_H

#include <bitset>
#include <cstdint>
#include <cstddef>
#include <glm/vec2.hpp>

using Vec2 = glm::vec2;
using Vec2D = glm::dvec2;

enum class Mouse: std::uint8_t {
	LEFT, RIGHT, MIDDLE,
	COUNT
};

enum class Keyboard: std::uint8_t {
	W, A, S, D,
	LEFT, RIGHT, UP, DOWN,
	CTRL, SHIFT,
	ESCAPE,
	COUNT
};

struct InputState {

	//	MOUSE BUTTONS

	std::bitset<std::size_t(Mouse::COUNT)>
		mouseDown,
		mousePressed,
		mouseReleased
		;

	bool mouseIsDown(Mouse button) const;
	bool mouseWasPressed(Mouse button) const;
	bool mouseWasReleased(Mouse button) const;

	//	MOUSE POSITION

	Vec2 mousePosition { 0.0f, 0.0f };
	bool mouseMoved { false };
	Vec2 mouseDelta { 0.0f, 0.0f };

	const Vec2& getMousePosition() const;
	bool mouseWasMoved() const;

	//	SCROLLING

	bool scrolled { false };
	Vec2D scrollAmount { 0.0, 0.0 };

	bool hasScrolled() const;
	const Vec2D& getScrollAmount() const;

	//	KEYBOARD

	std::bitset<std::size_t(Keyboard::COUNT)>
		keyDown,
		keyPressed,
		keyReleased
		;

	bool keyIsDown(Keyboard key) const;
	bool keyWasPressed(Keyboard key) const;
	bool keyWasReleased(Keyboard key) const;

	//	WINDOW SIZE

	Vec2 windowSize { 0.0f, 0.0f };
	bool windowResized { false };

	const Vec2& getWindowSize() const;
	const bool windowWasResized() const;

	//	ALL

	void resetChanges();

};

#endif
