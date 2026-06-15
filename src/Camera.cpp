#include "Camera.h"

Camera::Camera()
	:
		position(0.0f, 0.0f, 0.0f),
		speed(0.001f),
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
		position.x += speed;
	}
	if (movingRight) {
		position.x -= speed;
	}
	if (movingUp) {
		position.y -= speed;
	}
	if (movingDown) {
		position.y += speed;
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

glm::mat4 Camera::createViewMatrix() {
	glm::mat4 view(1.0f);
	view = glm::translate(view, position);
	return view;
}
