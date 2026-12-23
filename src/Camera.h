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
		void updateWindowSize(glm::vec2 windowSize);

		glm::mat4 createViewMatrix() const;
		const glm::mat4& getProjectionMatrix() const;
		glm::vec2 getWorldPosition(glm::vec2 screenCoords) const;

		void setLocked(bool value);

	private:

		void handleWindowResize(const InputState& input);
		void handleMouseWheel(const InputState& input);
		void handlePanControls(const InputState& input);

		glm::mat4 projection { 1.0f };

		bool locked { false };

		glm::vec2 windowSize { 0.0f, 0.0f };
		glm::vec2 center { 0.0f, 0.0f };

		float zoom { 1.0f };
		static constexpr float zoomFactor { 1.1f };
		static constexpr float minZoomLevel { 0.05f };
		static constexpr float maxZoomLevel { 8.0f };

		float moveSpeed { 100.0f };
		float gutterSize { 50.0f };

		bool movingLeft { false };
		bool movingRight { false };
		bool movingUp { false };
		bool movingDown { false };

		bool leftIndicatedBefore { false };
		bool rightIndicatedBefore { false };
		bool upIndicatedBefore { false };
		bool downIndicatedBefore { false };

};

#endif
