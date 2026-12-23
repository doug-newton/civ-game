#include "Camera.h"

void Camera::handleInput(const InputState& input) {
	handleWindowResize(input);
	handleMouseWheel(input);
	handlePanControls(input);
}

void Camera::frameUpdate(float delta) {
	if (locked) return;

	glm::vec2 direction {
		float(movingRight) - float(movingLeft),
		float(movingDown) - float(movingUp)
	};

	center += direction * (moveSpeed / zoom) * delta;
}

void Camera::updateWindowSize(glm::vec2 windowSize) {
	this->windowSize = windowSize;

	projection = glm::ortho(
		-windowSize.x/2,  windowSize.x/2,
		 windowSize.y/2, -windowSize.y/2,
		-1.0f, 1.0f
	);
}

glm::mat4 Camera::createViewMatrix() const {
	glm::mat4 view(1.0f);
	view = glm::scale(view, glm::vec3(zoom, zoom, 1.0f));
	view = glm::translate(view, -glm::vec3(center, 0.0f));
	return view;
}

const glm::mat4& Camera::getProjectionMatrix() const {
	return projection;
}

glm::vec2 Camera::getWorldPosition(glm::vec2 screenCoords) const {
	return center + (screenCoords - windowSize / 2.0f) / zoom;
}

void Camera::setLocked(bool value) {
	locked = value;
}

void Camera::handleWindowResize(const InputState& input) {
	if (!input.windowWasResized()) {
		return;
	}

	updateWindowSize(input.getWindowSize());
}

void Camera::handleMouseWheel(const InputState& input) {
	if (!input.hasScrolled()) {
		return;
	}

	glm::dvec2 scroll = input.getScrollAmount();
	glm::vec2 beforeZoom = getWorldPosition(input.getMousePosition());

	if (scroll.y < 0.0) {
		zoom /= zoomFactor;
	}
	else if (scroll.y > 0.0) {
		zoom *= zoomFactor;
	}

	zoom = glm::clamp(zoom, minZoomLevel, maxZoomLevel);

	glm::vec2 afterZoom = getWorldPosition(input.getMousePosition());
	center += beforeZoom - afterZoom;
}

void Camera::handlePanControls(const InputState& input) {
	float leftGutter = gutterSize;
	float rightGutter = windowSize.x - gutterSize;
	float topGutter = gutterSize;
	float bottomGutter = windowSize.y - gutterSize;

	glm::vec2 mousePos = input.getMousePosition();

	bool leftKeyDown =
		input.keyIsDown(Keyboard::LEFT) ||
		input.keyIsDown(Keyboard::A);

	bool rightKeyDown =
		input.keyIsDown(Keyboard::RIGHT) ||
		input.keyIsDown(Keyboard::D);

	bool upKeyDown =
		input.keyIsDown(Keyboard::UP) ||
		input.keyIsDown(Keyboard::W);

	bool downKeyDown =
		input.keyIsDown(Keyboard::DOWN) ||
		input.keyIsDown(Keyboard::S);

	bool inLeftGutter = (mousePos.x < leftGutter) && !rightKeyDown;
	bool inRightGutter = (mousePos.x > rightGutter) && !leftKeyDown;
	bool inTopGutter = (mousePos.y < topGutter) && !downKeyDown;
	bool inBottomGutter = (mousePos.y > bottomGutter) && !upKeyDown;

	bool leftIndicatedNow = leftKeyDown || inLeftGutter;
	bool rightIndicatedNow = rightKeyDown || inRightGutter;
	bool upIndicatedNow = upKeyDown || inTopGutter;
	bool downIndicatedNow = downKeyDown || inBottomGutter;

	movingLeft = leftIndicatedNow &&
		(!rightIndicatedNow || (rightIndicatedBefore && (!leftIndicatedBefore || movingLeft)));

	movingRight = rightIndicatedNow && !movingLeft;

	movingUp = upIndicatedNow &&
		(!downIndicatedNow || (downIndicatedBefore && (!upIndicatedBefore || movingUp)));

	movingDown = downIndicatedNow && !movingUp;

	leftIndicatedBefore = leftIndicatedNow;
	rightIndicatedBefore = rightIndicatedNow;
	upIndicatedBefore = upIndicatedNow;
	downIndicatedBefore = downIndicatedNow;
}
