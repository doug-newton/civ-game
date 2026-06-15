#ifndef CAMERA_H
#define CAMERA_H

#include "InputListener.h"
#include "Shader.h"
#include <glm/glm.hpp>

class Camera: public InputListener {
	public:

		Camera();
		void update();

		void keyCallback(int key, int scanCode, int action, int mods) override;
		void scrollCallback(double xOffset, double yOffset) override;
		glm::mat4 createViewMatrix();

	private:
		glm::vec3 position;
		glm::vec3 zoom;

		float moveSpeed;
		float zoomSpeed;

		bool movingLeft;
		bool movingRight;
		bool movingUp;
		bool movingDown;

		bool leftPressed;
		bool rightPressed;
		bool upPressed;
		bool downPressed;

};

#endif
