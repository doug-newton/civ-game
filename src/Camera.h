#ifndef CAMERA_H
#define CAMERA_H

#include "Shader.h"
#include <glm/glm.hpp>
#include "InputState.h"

class Camera {
	public:

		Camera();
		void update(float delta, const InputState& input);
		void handleInput(const InputState& input);

		void handleWindowResize(const InputState& input);
		void updateWindowSize(glm::vec2 windowSize);
		void handleKeyboard(const InputState& input);
		void handleMouseWheel(const InputState& input);
		void handleMousePosition(const InputState& input);

		glm::mat4 createViewMatrix();

		void setLocked(bool value);

	private:
		bool locked;

		glm::vec3 position;
		glm::vec3 zoom;

		float moveSpeed;
		float zoomSpeed;
		float minZoomLevel;
		float gutterSize;

		bool movingLeft;
		bool movingRight;
		bool movingUp;
		bool movingDown;

		bool leftPressed;
		bool rightPressed;
		bool upPressed;
		bool downPressed;

		bool inLeftGutter;
		bool inRightGutter;
		bool inTopGutter;
		bool inBottomGutter;

		float windowWidth;
		float windowHeight;

};

#endif
