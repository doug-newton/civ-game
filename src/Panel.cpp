#include "Panel.h"
#include "ResourceProvider.h"

Panel::Panel()
	:
		color(1.0f, 1.0f, 1.0f)
{
}

void Panel::render() {
	if (shader == nullptr) {
		shader = ResourceProvider::getShaderManager().getShader("single-color");
	}
	if (vao == nullptr) {
		vao = ResourceProvider::getVaoManager().getVao(VaoPrimitive::PLAIN_QUAD);
	}

	glm::mat4 model(1.0f);
	model = glm::translate(model, glm::vec3(position.x, position.y, 0.0f));
	model = glm::scale(model, glm::vec3(size.x, size.y, 0.0f));

	shader->bind();
	shader->setUniform("color", color);
	shader->setUniform("model", model);
	vao->drawElements();
}

void Panel::setColor(float r, float g, float b) {
	color.x = r;
	color.y = g;
	color.z = b;
}
