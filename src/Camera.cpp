#include "Camera.h"

void Camera::handleInput(const InputState& input) {
	handleWindowResize(input);
	handleKeyboard(input);
	handleMouseWheel(input);
	handleMousePosition(input);
}

void Camera::frameUpdate(float delta) {
	if (locked) return;

	if (movingLeft) {
		position.x += moveSpeed * delta;
	}
	if (movingRight) {
		position.x -= moveSpeed * delta;
	}
	if (movingUp) {
		position.y += moveSpeed * delta;
	}
	if (movingDown) {
		position.y -= moveSpeed * delta;
	}
}

void Camera::handleWindowResize(const InputState& input) {
	if (!input.windowWasResized()) {
		return;
	}

	updateWindowSize(input.getWindowSize());
}

void Camera::updateWindowSize(glm::vec2 windowSize) {
	windowWidth = windowSize.x;
	windowHeight = windowSize.y;

	projection = glm::ortho(
		-windowWidth/2,  windowWidth/2,
		 windowHeight/2, -windowHeight/2,
		-1.0f, 1.0f
	);

	windowProjection = glm::ortho(
		 0.0f, windowWidth,
		 windowHeight, 0.0f,
		-1.0f, 1.0f
	);
}

void Camera::handleKeyboard(const InputState& input) {

	//	KEY PRESSED

	if (input.keyWasPressed(Keyboard::W) || input.keyWasPressed(Keyboard::UP)) {
		upPressed = movingUp = true;
		movingDown = false;
	}

	if (input.keyWasPressed(Keyboard::A) || input.keyWasPressed(Keyboard::LEFT)) {
		leftPressed = movingLeft = true;
		movingRight = false;
	}

	if (input.keyWasPressed(Keyboard::S) || input.keyWasPressed(Keyboard::DOWN)) {
		downPressed = movingDown = true;
		movingUp = false;
	}

	if (input.keyWasPressed(Keyboard::D) || input.keyWasPressed(Keyboard::RIGHT)) {
		rightPressed = movingRight = true;
		movingLeft = false;
	}

	//	KEY RELEASED

	if (input.keyWasReleased(Keyboard::W) || input.keyWasReleased(Keyboard::UP)) {
		upPressed = movingUp = false;
		movingDown = downPressed;
	}

	if (input.keyWasReleased(Keyboard::A) || input.keyWasReleased(Keyboard::LEFT)) {
		leftPressed = movingLeft = false;
		movingRight = rightPressed;
	}

	if (input.keyWasReleased(Keyboard::S) || input.keyWasReleased(Keyboard::DOWN)) {
		downPressed = movingDown = false;
		movingUp = upPressed;
	}

	if (input.keyWasReleased(Keyboard::D) || input.keyWasReleased(Keyboard::RIGHT)) {
		rightPressed = movingRight = false;
		movingLeft = leftPressed;
	}
}

void Camera::handleMouseWheel(const InputState& input) {
	if (!input.hasScrolled()) {
		return;
	}

	glm::dvec2 scroll = input.getScrollAmount();

	if (scroll.y < 0.0) {
		zoom.x -= zoomSpeed;
		zoom.y -= zoomSpeed;
		if (zoom.x < minZoomLevel) {
			zoom.x = minZoomLevel;
			zoom.y = minZoomLevel;
		}
	}
	else if (scroll.y > 0.0) {
		zoom.x += zoomSpeed;
		zoom.y += zoomSpeed;
	}
}

void Camera::handleMousePosition(const InputState& input) {
	if (!input.mouseWasMoved()) return;
	if (locked) return;

	const glm::vec2& mousePos = input.getMousePosition();
	float x = mousePos.x;
	float y = mousePos.y;

	float leftGutter = gutterSize;
	float rightGutter = windowWidth - gutterSize;
	float topGutter = gutterSize;
	float bottomGutter = windowHeight - gutterSize;

	bool movingLeftOrRight = movingLeft || movingRight;
	bool movingUpOrDown = movingUp || movingDown;

	//	check left gutter

	//	in bounds of the gutter
	if (x < leftGutter) {

		/*
		 * Only process during entry of the gutter (by checking if
		 * the flag is not already true), and only if not already
		 * moving in the x-axis by whatever means.
		 *
		 * If the arrows or WASD keys are already being used to
		 * move in the x-axis, neither the entry nor exit of the
		 * gutter will be processed because inLeftGutter wasn't set
		 * when the cursor was in bounds.
		 */

		if (!inLeftGutter && !movingLeftOrRight) {
			inLeftGutter = true;
			movingLeft = true;
		}
	}
	//	leaving the gutter (out of the boundary and inLeftGutter was previously true)
	else if (inLeftGutter) {
		inLeftGutter = false;
		movingLeft = false;
	}

	//	check right gutter

	if (x > rightGutter) {
		if (!inRightGutter && !movingLeftOrRight) {
			inRightGutter = true;
			movingRight = true;
		}
	}
	else if (inRightGutter) {
		inRightGutter = false;
		movingRight = false;
	}

	//	check top gutter

	if (y < topGutter) {
		if (!inTopGutter && !movingUpOrDown) {
			inTopGutter = true;
			movingUp = true;
		}
	}
	else if (inTopGutter) {
		inTopGutter = false;
		movingUp = false;
	}

	//	check bottom gutter

	if (y > bottomGutter) {
		if (!inBottomGutter && !movingUpOrDown) {
			inBottomGutter = true;
			movingDown = true;
		}
	}
	else if (inBottomGutter) {
		inBottomGutter = false;
		movingDown = false;
	}
}

glm::mat4 Camera::createViewMatrix() {
	glm::mat4 view(1.0f);
	view = glm::translate(view, position);
	view = glm::scale(view, zoom);
	return view;
}

const glm::mat4& Camera::getProjectionMatrix() {
	return projection;
}

glm::vec2 Camera::getWorldPosition(glm::vec2 screenCoords) {
	/*
	 * Convert the screen cursor position to NDC [-1, +1].
	 * Then, reverse the transformation from world to screen
	 * to get to the position in the world.
	 */
	glm::vec4 world_pos(screenCoords.x, screenCoords.y, 0.0f, 1.0f);
	world_pos = windowProjection * world_pos;
	glm::mat4 worldToScreen = projection * createViewMatrix();
	world_pos = glm::inverse(worldToScreen) * world_pos;

	return glm::vec2(world_pos);
}

void Camera::setLocked(bool value) {
	locked = value;
}
