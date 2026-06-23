#ifndef TEXT_H
#define TEXT_H

//	everything is going to go in this class, basically
//	proof-of-concept text rendering
//	it owns everything: the VAO, the font texture, and the rendering logic

#include "glad_and_glfw.h"
#include "Shader.h"
#include "Texture.h"
#include "Vao.h"
#include "TextVao.h"
#include <memory>
#include <string>
#include <glm/glm.hpp>

class Text {

	public:
		Text(const std::string& text);
		void render();

	private:
		std::string text;

		//	created using ShaderManager
		std::shared_ptr<Shader> shader;
		//	created using FontAtlasBuilder
		std::shared_ptr<Texture> texture;
		//	created onshore
		std::shared_ptr<TextVao> vao;
		std::shared_ptr<Vao> testVao;

		TextVao createTextVao();
		Vao createNormalUVVao();

		float x;
		float y;
		float width;
		float height;

		glm::mat4 projection;

};

#endif
