#pragma once

#include"lve_descriptors.hpp"
#include"lve_window.hpp"
#include"lve_device.hpp"
#include"lve_GameObject.hpp"
#include"lve_renderer.hpp"

#include<vector>
#include<memory>
namespace lve {
	class FirstApp 
	{
	public:
		static constexpr int WIDTH = 800;
		static constexpr int HEIGHT= 600;

		FirstApp();
		~FirstApp();
		FirstApp(const FirstApp&) = delete;
		FirstApp& operator=(const FirstApp&) = delete;
		void run();
		
	private:
		void loadGameObject();


		LveWindow lveWindow{ WIDTH,HEIGHT,"HelloVulkan!" };
		LveDevice lveDevice{ lveWindow };
		LveRenderer lveRenderer{ lveWindow,lveDevice };

		std::unique_ptr<LveSwapChain> lveSwapChain;
		std::vector<VkCommandBuffer> commandBuffers;

		std::unique_ptr<LveDescriptorPool> globalPool{};
		LveGameObject::Map gameObjects;

		float MAX_FRAME_TIME{0.1f};
		//LvePipeLine lvePipline{lveDevice, "Src/shaders/simple_shader.vert.spv", "Src/shaders/simple_shader.frag.spv",LvePipeLine::defaultPiplineConfigInfo(WIDTH,HEIGHT)};
	};
}