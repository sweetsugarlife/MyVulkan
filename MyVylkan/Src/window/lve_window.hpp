#pragma once
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <string>
namespace lve {
	class LveWindow {
	private:
		static void framebufferResizeCallback(GLFWwindow* window, int width, int height);
		void InitWindow();
		int width;
		int height;
		bool framebufferResized = false;

		std::string windowName;

		GLFWwindow* ptr_window;
	public:
		LveWindow(int _width, int _height , std::string _windowName);
		~LveWindow();
		LveWindow(const LveWindow&) = delete;
		LveWindow& operator=(const LveWindow&) = delete;

		bool wasWindowResized() {
			return framebufferResized;
		}
		void resetWindowResizeFlag() { framebufferResized = false; };
		GLFWwindow* getGLFWwindow()const { return ptr_window; }
		bool shouldColse();
		VkExtent2D getExtent() {
			return{static_cast<uint32_t>(width),static_cast<uint32_t>(height) };
		}

		void createWindowSurface(VkInstance instance, VkSurfaceKHR* ptr_surface);
	};

}