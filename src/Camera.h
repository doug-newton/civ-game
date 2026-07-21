#ifndef CAMERA_H
#define CAMERA_H

#include "InputListener.h"
#include "Shader.h"
#include <glm/glm.hpp>

class Camera: public InputListener {
	public:

		Camera();
		void update(float delta);

		void windowSizeCallback(float width, float height) override;
		void keyCallback(int key, int scanCode, int action, int mods) override;
		void scrollCallback(double xOffset, double yOffset) override;
		void cursorPosCallback(double x, double y) override;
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
