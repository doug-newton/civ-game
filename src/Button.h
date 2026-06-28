#ifndef BUTTON_H
#define BUTTON_H

#include "MainMenuMessage.h"
#include "Shader.h"
#include "Vao.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include "Text.h"
#include <string>
#include "LayoutRect.h"

class MainMenuState;

class Button: public LayoutRect {

	public:

		Button(MainMenuState *mainMenu);

		Button(Button&& other) noexcept;

		void setMessage(MainMenuMessage message);
		void setText(const std::string& value);
		void onClick();
		void render();
		void setColor(float r, float g, float b);
		void getAABB(float *top, float *right, float *bottom, float *left);

		void createAttachments();

	private:

		MainMenuState *mainMenu;
		MainMenuMessage message;
		glm::vec3 color;
		std::shared_ptr<Shader> shader;
		std::shared_ptr<Vao> vao;

		Text text;
};

#endif
