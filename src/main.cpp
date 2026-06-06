#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "vao.h"
#include "ShaderProgram.h"
#include "GLFWInstance.h"
#include "WindowContext.h"

void processInput(GLFWwindow *window);

int main(int argc, char **argv) {
	GLFWInstance glfwInstance;

	WindowContext window("GLFW Window", 640, 480);

	try {
		{
			VertexArrayObject vao = createSquareVao();
			ShaderProgram shaderProgram("basic");
			glm::mat4 model = glm::mat4(1.0f);
			model = glm::translate(model, glm::vec3(0.19f, 0.10f, 0.0f));

			while (!window.shouldClose()) {
				window.pollEvents();

				shaderProgram.bind();
				shaderProgram.setUniform("model", model);
				vao.render();

				window.swapBuffers();
			}
		}
	}
	catch (std::exception& ex) {
		std::cout << ex.what() << "\n";
	}

	return 0;
}
