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

	{
		ShaderProgram shaderProgram("basic");
		VertexArrayObject vao{};
		glm::mat4 model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.19f, 0.10f, 0.0f));

		try {
			vao = createSquareVao();
		}
		catch (std::exception& ex) {
			std::cout << ex.what() << "\n";
			return 1;
		}

		try {
			while (!glfwWindowShouldClose(window)) {
				processInput(window);

				shaderProgram.bind();
				shaderProgram.setUniform("model", model);
				glBindVertexArray(vao.vaoID);
				glDrawElements(GL_TRIANGLES, vao.numElements, GL_UNSIGNED_INT, (GLvoid*)0);

				glfwSwapBuffers(window);
				glfwPollEvents();
			}
		}
		catch (std::exception& ex) {
			std::cout << ex.what() << "\n";
		}

		glDeleteVertexArrays(1, &vao.vaoID);
		glDeleteBuffers(vao.numBuffers, vao.bufferIDs);

	}

	glfwTerminate();

	return 0;
}

void processInput(GLFWwindow *window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, GLFW_TRUE);
	}
}

