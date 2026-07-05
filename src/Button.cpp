#include "Button.h"
#include "MainMenuState.h"
#include "ResourceProvider.h"

Button::Button(MainMenuState *mainMenu)
	:
		mainMenu(mainMenu),
		message(MainMenuMessage::NO_MESSAGE),
		position(0.0f, 0.0f, 0.0f),
		size(1.0f, 1.0f, 1.0f),
		color(1.0f, 1.0f, 1.0f)
{
	createLayout();
	setLayoutRectPosition(position.x, position.y);
	setLayoutRectSize(size.x, size.y);
}

Button::Button(Button&& other) noexcept
	:
		mainMenu(other.mainMenu),
		message(other.message),
		position(other.position),
		size(other.size),
		color(other.color),
		text(std::move(other.text))
{
	createLayout();
	setLayoutRectPosition(position.x, position.y);
	setLayoutRectSize(size.x, size.y);
}

void Button::onLayoutSetPosition(float x, float y) {
	setPosition(x, y);
}

void Button::onLayoutSetSize(float x, float y) {
	setSize(x, y);
}

void Button::createLayout() {
	align(
		&text,
		Align::CENTER,
		Align::CENTER
	);

	constrain(
		&text,
		ConstraintDim::HEIGHT,
		ConstraintMethod::EXACT,
		ConstraintFactorType::FRACTION,
		0.60f
	);

	constrainSelf(
		&text,
		ConstraintDim::WIDTH,
		ConstraintMethod::MIN,
		ConstraintFactorType::MARGIN_FRACTION,
		0.10f
	);
}

void Button::setMessage(MainMenuMessage message) {
	this->message = message;
}

void Button::setText(const std::string& value) {
	text.setText(value);
}

void Button::onClick() {
	mainMenu->onMessage(message);
}

void Button::render() {
	if (shader == nullptr) {
		shader = ResourceProvider::getShaderManager().getShader("single-color");
	}
	if (vao == nullptr) {
		vao = ResourceProvider::getVaoManager().getVao(VaoPrimitive::PLAIN_QUAD);
	}

	glm::mat4 model(1.0f);
	model = glm::translate(model, position);
	model = glm::scale(model, size);

	shader->bind();
	shader->setUniform("model", model);
	shader->setUniform("color", color);

	vao->drawElements();

	text.render();
}

void Button::setPosition(float x, float y) {
	position.x = x;
	position.y = y;
	setLayoutRectPosition(x, y);
}

void Button::setSize(float w, float h) {
	size.x = w;
	size.y = h;
	setLayoutRectSize(w, h);
}

void Button::setColor(float r, float g, float b) {
	color.r = r;
	color.g = g;
	color.b = b;
}

void Button::getAABB(float *top, float *right, float *bottom, float *left) {
	*top = position.y + size.y/2;
	*right = position.x + size.x/2;
	*bottom = position.y - size.y/2;
	*left = position.x - size.x/2;
}
