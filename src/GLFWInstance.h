#ifndef GLFW_INSTANCE
#define GLFW_INSTANCE


#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <stdexcept>

class GLFWInstance {
	public:
		GLFWInstance();
		~GLFWInstance();
};

#endif
