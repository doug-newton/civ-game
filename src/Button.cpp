#include "Button.h"
#include "MainMenuState.h"
#include "ResourceProvider.h"

Button::Button(MainMenuState *mainMenu)
	:
		LayoutRect(),
		mainMenu(mainMenu),
		message(MainMenuMessage::NO_MESSAGE),
		color(1.0f, 1.0f, 1.0f)
{
	createAttachments();
}

Button::Button(Button&& other) noexcept
	:
		LayoutRect(std::move(other)),
		mainMenu(other.mainMenu),
		message(other.message),
		color(other.color),
		text(std::move(other.text))
{
	createAttachments();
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
	model = glm::translate(model, getPosition());
	model = glm::scale(model, getSize());

	shader->bind();
	shader->setUniform("model", model);
	shader->setUniform("color", color);

	vao->drawElements();

	text.render();
}

void Button::setColor(float r, float g, float b) {
	color.r = r;
	color.g = g;
	color.b = b;
}

void Button::getAABB(float *top, float *right, float *bottom, float *left) {
	glm::vec3 position = getPosition();
	glm::vec3 size = getSize();

	*top = position.y + size.y/2;
	*right = position.x + size.x/2;
	*bottom = position.y - size.y/2;
	*left = position.x - size.x/2;
}

void Button::createAttachments() {
	addChildAttachment(
		AlignmentType::CENTER,
		AlignmentType::CENTER,
		&text,
		AlignmentType::CENTER,
		AlignmentType::CENTER
	);
}
