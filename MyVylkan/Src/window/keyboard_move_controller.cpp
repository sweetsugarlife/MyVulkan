#include "keyboard_move_controller.hpp"
#include<limits>

namespace lve {
	void KeyboardMovementController::moveInPlaneXZ(GLFWwindow* window, float dt, LveGameObject& gameObject)
	{

		glm::vec3 rotate{ 0 };
		if (glfwGetKey(window, Keys.LookRight) == GLFW_PRESS) {
			rotate.y += 1.0f;
		}
		if (glfwGetKey(window, Keys.LookLeft) == GLFW_PRESS) {
			rotate.y -= 1.0f;
		}
		if (glfwGetKey(window, Keys.LookUp) == GLFW_PRESS) {
			rotate.z += 1.0f;
		}
		if (glfwGetKey(window, Keys.LookDown) == GLFW_PRESS) {
			rotate.z -= 1.0f;
		}
		if (glm::dot(rotate, rotate) > std::numeric_limits<float>::epsilon()) {
			gameObject.transform.rotation += lookSpeed * dt * glm::normalize(rotate);
		}
		gameObject.transform.rotation.x = glm::clamp(gameObject.transform.rotation.x, -1.5f, 1.5f);
		gameObject.transform.rotation.y = glm::mod(gameObject.transform.rotation.y, glm::two_pi<float>());

		float yaw = gameObject.transform.rotation.y;
		const glm::vec3 fowardDir(sin(yaw), 0.f, cos(yaw));
		const glm::vec3 rightDir(fowardDir.z, 0.f, -fowardDir.x);
		const glm::vec3 upDir(0.f, -1.f, 0.f);
		glm::vec3 moveDir(0.f);
		if (glfwGetKey(window, Keys.moveForward) == GLFW_PRESS)moveDir += fowardDir;
		if (glfwGetKey(window, Keys.moveBackward) == GLFW_PRESS)moveDir -= fowardDir;

		if (glfwGetKey(window, Keys.moveRight) == GLFW_PRESS)moveDir += rightDir;
		if (glfwGetKey(window, Keys.moveLeft) == GLFW_PRESS)moveDir -= rightDir;

		if (glfwGetKey(window, Keys.moveUp) == GLFW_PRESS)moveDir += upDir;
		if (glfwGetKey(window, Keys.moveDown) == GLFW_PRESS)moveDir -= upDir;

		if (glm::dot(moveDir, moveDir) > std::numeric_limits<float>::epsilon()) {
			gameObject.transform.translation += moveSpeed * dt * glm::normalize(moveDir);
		}

	}
}