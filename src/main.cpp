#include <iostream>
#include "gl_init.h"
#include "shaders.h"
#include "vao.h"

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

	GLuint shaderProgramID;
	VertexArrayObject vao{};

	try {
		shaderProgramID = createProgram();
		vao = createSquareVao();
	}
	catch (std::exception& ex) {
		std::cout << ex.what() << "\n";
		return 1;
	}

	while (!glfwWindowShouldClose(window)) {
		processInput(window);

		glUseProgram(shaderProgramID);
		glBindVertexArray(vao.vaoID);
		glDrawElements(GL_TRIANGLES, vao.numElements, GL_UNSIGNED_INT, (GLvoid*)0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteVertexArrays(1, &vao.vaoID);
	glDeleteBuffers(vao.numBuffers, vao.bufferIDs);
	glDeleteProgram(shaderProgramID);

	glfwTerminate();

	return 0;
}

void processInput(GLFWwindow *window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, GLFW_TRUE);
	}
}

