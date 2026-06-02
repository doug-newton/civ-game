#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "gl_init.h"
#include "vao.h"
#include "ShaderProgram.h"

void processInput(GLFWwindow *window);

int main(int argc, char **argv) {
	GLFWwindow* window = nullptr;

	try {
		initGLFW();
		window = createWindow("GLFW Window", 640, 480);
	} catch (std::exception& ex) {
		std::cout << ex.what() << "\n";
		return 1;
	}

	try {
		{
			VertexArrayObject vao = createSquareVao();
			ShaderProgram shaderProgram("basic");
			glm::mat4 model = glm::mat4(1.0f);
			model = glm::translate(model, glm::vec3(0.19f, 0.10f, 0.0f));

			while (!glfwWindowShouldClose(window)) {
				processInput(window);

				shaderProgram.bind();
				shaderProgram.setUniform("model", model);
				vao.render();
				glfwSwapBuffers(window);
				glfwPollEvents();
			}
		}
	}
	catch (std::exception& ex) {
		std::cout << ex.what() << "\n";
	}

	glfwTerminate();

	return 0;
}

void processInput(GLFWwindow *window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, GLFW_TRUE);
	}
}

