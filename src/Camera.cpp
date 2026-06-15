#include "Camera.h"

Camera::Camera()
	:
		position(0.0f, 0.0f, 0.0f),
		zoom(1.0f, 1.0f, 1.0f),
		moveSpeed(0.001f),
		zoomSpeed(0.01f),
		movingLeft(false),
		movingRight(false),
		movingUp(false),
		movingDown(false),
		leftPressed(false),
		rightPressed(false),
		upPressed(false),
		downPressed(false)
{
}

void Camera::update() {
	if (movingLeft) {
		position.x += moveSpeed;
	}
	if (movingRight) {
		position.x -= moveSpeed;
	}
	if (movingUp) {
		position.y -= moveSpeed;
	}
	if (movingDown) {
		position.y += moveSpeed;
	}
}

void Camera::keyCallback(int key, int scanCode, int action, int mods) {
	if (action == GLFW_PRESS) {
		switch (key) {
			case GLFW_KEY_LEFT:
			case GLFW_KEY_A:
				leftPressed = movingLeft = true;
				movingRight = false;
				break;
			case GLFW_KEY_RIGHT:
			case GLFW_KEY_D:
				rightPressed = movingRight = true;
				movingLeft = false;
				break;
			case GLFW_KEY_UP:
			case GLFW_KEY_W:
				upPressed = movingUp = true;
				movingDown = false;
				break;
			case GLFW_KEY_DOWN:
			case GLFW_KEY_S:
				downPressed = movingDown = true;
				movingUp = false;
				break;
			default:
				break;
		}
	}
	else if (action == GLFW_RELEASE) {
		switch (key) {
			case GLFW_KEY_LEFT:
			case GLFW_KEY_A:
				leftPressed = movingLeft = false;
				movingRight = rightPressed;
				break;
			case GLFW_KEY_RIGHT:
			case GLFW_KEY_D:
				rightPressed = movingRight = false;
				movingLeft = leftPressed;
				break;
			case GLFW_KEY_UP:
			case GLFW_KEY_W:
				upPressed = movingUp = false;
				movingDown = downPressed;
				break;
			case GLFW_KEY_DOWN:
			case GLFW_KEY_S:
				downPressed = movingDown = false;
				movingUp = upPressed;
				break;
			default:
				break;
		}
	}
}

void Camera::scrollCallback(double xOffset, double yOffset) {
	if (yOffset < 0.0) {
		zoom.x -= zoomSpeed;
		zoom.y -= zoomSpeed;
	}
	else if (yOffset > 0.0) {
		zoom.x += zoomSpeed;
		zoom.y += zoomSpeed;
	}
}

glm::mat4 Camera::createViewMatrix() {
	glm::mat4 view(1.0f);
	view = glm::translate(view, position);
	view = glm::scale(view, zoom);
	return view;
}
