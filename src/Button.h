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
#include "LayoutRectUser.h"

class MainMenuState;

class Button: public LayoutRectUser {

	public:

		Button(MainMenuState *mainMenu);
		Button(Button&& other) noexcept;

		void onLayoutSetPosition(float x, float y) override;
		void onLayoutSetSize(float x, float y) override;

		void setMessage(MainMenuMessage message);
		void setText(const std::string& value);
		void onClick();
		void render();
		void setPosition(float x, float y);
		void setSize(float w, float h);
		void setColor(float r, float g, float b);
		void getAABB(float *top, float *right, float *bottom, float *left);

	private:

		void createAttachments();

		MainMenuState *mainMenu;
		MainMenuMessage message;
		glm::vec3 position;
		glm::vec3 size;
		glm::vec3 color;
		std::shared_ptr<Shader> shader;
		std::shared_ptr<Vao> vao;

		Text text;
};

#endif
