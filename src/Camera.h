#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "InputState.h"

class Camera {
	public:

		Camera() = default;

		void handleInput(const InputState& input);
		void frameUpdate(float delta);

		void handleWindowResize(const InputState& input);
		void updateWindowSize(glm::vec2 windowSize);
		void handleKeyboard(const InputState& input);
		void handleMouseWheel(const InputState& input);
		void handleMousePosition(const InputState& input);

		glm::mat4 createViewMatrix();
		const glm::mat4& getProjectionMatrix();
		glm::vec2 getWorldPosition(glm::vec2 screenCoords);

		void setLocked(bool value);

	private:

		glm::mat4 projection { 1.0f };
		glm::mat4 windowProjection { 1.0f };

		bool locked { false };

		glm::vec3 position { 0.0f, 0.0f, 0.0f };
		glm::vec3 zoom { 1.0f, 1.0f, 1.0f };

		float moveSpeed { 100.0f };
		float zoomSpeed { 0.1f };
		float minZoomLevel { 0.05f };
		float gutterSize { 50.0f };

		bool movingLeft { false };
		bool movingRight { false };
		bool movingUp { false };
		bool movingDown { false };

		bool leftPressed { false };
		bool rightPressed { false };
		bool upPressed { false };
		bool downPressed { false };

		bool inLeftGutter { false };
		bool inRightGutter { false };
		bool inTopGutter { false };
		bool inBottomGutter { false };

		float windowWidth { 640.0f };
		float windowHeight { 480.0f };

};

#endif
