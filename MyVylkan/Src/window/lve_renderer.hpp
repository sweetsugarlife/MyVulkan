#pragma once
#include"lve_window.hpp"
#include"lve_device.hpp"
#include"lve_swap_chain.hpp"
#include"lve_model.hpp"
#include<cassert>

#include<vector>
#include<memory>
namespace lve {
	class LveRenderer
	{
	public:

		LveRenderer(LveWindow &window,LveDevice& device);
		~LveRenderer();

		LveRenderer(const LveRenderer&) = delete;
		LveRenderer &operator=(const LveRenderer&)=delete;

		VkRenderPass getSwapChainRenderPass() const { return lveSwapChain->getRenderPass(); }
		float getAspectRadio() const { return lveSwapChain->extentAspectRatio(); }
		bool IsFrameInProgress() const { return IsFrameStarted; }
		VkCommandBuffer getCurrentCommandBuffer()const 
		{ 
			assert(IsFrameStarted && "Cannot get command buffer when frame not in prograss");
			return commandBuffers[currentFrameIndex];
		}


		VkCommandBuffer beginFrame();
		void enfFrame();
		void beginSwapChainRenderPass(VkCommandBuffer commandBuffer);
		void endSwapChainRenderPass(VkCommandBuffer commandBuffer);
		int getFrameIndex()const {
			assert(IsFrameStarted && "Cannot get frameIndex when frame not in progress");
			return currentFrameIndex;
		}

	private:
		void createCommandBuffers();
		void freeCommandBuffers();
		void recreateSwapChain();

		LveWindow& lveWindow;
		LveDevice& lveDevice;
		std::unique_ptr<LveSwapChain> lveSwapChain;
		std::vector<VkCommandBuffer> commandBuffers;

		uint32_t currentImageIndex;
		int currentFrameIndex;
		bool IsFrameStarted;

		//LvePipeLine lvePipline{lveDevice, "Src/shaders/simple_shader.vert.spv", "Src/shaders/simple_shader.frag.spv",LvePipeLine::defaultPiplineConfigInfo(WIDTH,HEIGHT)};
	};
}