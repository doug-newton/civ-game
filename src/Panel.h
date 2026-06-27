#ifndef PANEL_H
#define PANEL_H

#include <glm/glm.hpp>
#include <memory>
#include "LayoutRect.h"
#include "Shader.h"
#include "Vao.h"

class Panel : public LayoutRect {

	public:
		Panel();
		void setColor(float r, float g, float b);
		void render();

	private:
		glm::vec3 color;
		std::shared_ptr<Shader> shader;
		std::shared_ptr<Vao> vao;

};

#endif
