#ifndef TEXT_H
#define TEXT_H

#include "glad_and_glfw.h"
#include "Vao.h"
#include "Shader.h"
#include "Texture.h"
#include <string>
#include <memory>
#include <glm/glm.hpp>
#include "LayoutRectUser.h"

class Text: public LayoutRectUser {

	public:
		Text();

		void onLayoutSetPosition(float x, float y) override;
		void onLayoutSetSize(float x, float y) override;

		void render();
		void setPosition(float x, float y);
		void setCharWidth(float w);
		void setCharHeight(float h);
		void setText(const std::string& value);

	private:
		bool isInit;

		glm::vec3 position;
		glm::vec2 size;
		glm::vec2 charSize;
		std::string text;

		Vao vao;
		GLuint instanceBufferID;
		std::shared_ptr<Shader> shader;
		std::shared_ptr<Texture> texture;

		void init();
		Vao createVao();
		void loadTextIntoInstanceBuffer();

};

#endif
