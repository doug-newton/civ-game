#ifndef INPUT_STATE_H
#define INPUT_STATE_H

#include <bitset>
#include <cstdint>
#include <cstddef>
#include <glm/vec2.hpp>

class InputPoller;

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

	public:

		friend class InputPoller;

		//	MOUSE BUTTONS

		bool mouseIsDown(Mouse button) const;
		bool mouseWasPressed(Mouse button) const;
		bool mouseWasReleased(Mouse button) const;

		//	MOUSE POSITION

		glm::vec2 getMousePosition() const;
		bool mouseWasMoved() const;

		//	SCROLLING

		bool hasScrolled() const;
		glm::dvec2 getScrollAmount() const;

		//	KEYBOARD

		bool keyIsDown(Keyboard key) const;
		bool keyWasPressed(Keyboard key) const;
		bool keyWasReleased(Keyboard key) const;

		//	WINDOW SIZE

		glm::vec2 getWindowSize() const;
		bool windowWasResized() const;

		//	ALL

		void resetChanges();

	private:

		//	MOUSE BUTTONS

		std::bitset<std::size_t(Mouse::COUNT)>
			mouseDown,
			mousePressed,
			mouseReleased
				;

		//	MOUSE POSITION

		glm::vec2 mousePosition { 0.0f, 0.0f };
		bool mouseMoved { false };
		glm::vec2 mouseDelta { 0.0f, 0.0f };

		//	SCROLLING

		bool scrolled { false };
		glm::dvec2 scrollAmount { 0.0, 0.0 };

		//	KEYBOARD

		std::bitset<std::size_t(Keyboard::COUNT)>
			keyDown,
			keyPressed,
			keyReleased
				;

		//	WINDOW SIZE

		glm::vec2 windowSize { 0.0f, 0.0f };
		bool windowResized { false };

};

#endif
