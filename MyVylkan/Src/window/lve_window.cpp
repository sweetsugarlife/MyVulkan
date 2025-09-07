#include "lve_window.hpp"
#include <stdexcept>
namespace lve {
	void LveWindow::framebufferResizeCallback(GLFWwindow* window, int width, int height)
	{
		auto lveWindow = reinterpret_cast<LveWindow*>(glfwGetWindowUserPointer(window));
		lveWindow->framebufferResized = true;
		lveWindow->width=width;
		lveWindow->height = height;

	}
	void LveWindow::InitWindow()
	{
		glfwInit();
		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
		glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

		ptr_window = glfwCreateWindow(width, height, windowName.c_str(), nullptr,nullptr);
		glfwSetWindowUserPointer(ptr_window, this);
		glfwSetFramebufferSizeCallback(ptr_window, framebufferResizeCallback);
	}
	bool LveWindow::shouldColse()
	{
		return glfwWindowShouldClose(ptr_window);
	}
	LveWindow::LveWindow(int _width, int _height, std::string _windowName) :width{ _width }, height{ _height }, windowName{ _windowName }
	{
		InitWindow();
	}
	LveWindow::~LveWindow()
	{
		glfwDestroyWindow(ptr_window);
		glfwTerminate();
	}
	void LveWindow::createWindowSurface(VkInstance instance, VkSurfaceKHR* surface)
	{
		if (glfwCreateWindowSurface(instance, ptr_window, nullptr, surface) != VK_SUCCESS) {
			throw std::runtime_error("falied to create window surface");
		}
	}
}