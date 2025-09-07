#pragma once
#include"../window/lve_window.hpp"
#include"../window/lve_device.hpp"
#include"../window/lve_pipline.hpp"
#include"../window/lve_GameObject.hpp"
#include"../window/lve_camera.hpp"
#include"../window/lve_frame_info.hpp"

#include<vector>
#include<memory>
namespace lve {
	class PointLightSystem
	{
	public:

		PointLightSystem(LveDevice& device,VkRenderPass renderPass,VkDescriptorSetLayout globalSetLayout);
		~PointLightSystem();
		PointLightSystem(const PointLightSystem&) = delete;
		PointLightSystem& operator=(const PointLightSystem&) = delete;

		void updata(FrameInfo& frameInfo, GlobalUbo& ubo);
		void render(FrameInfo& FrameInfo);
	private:
		void createPipelineLayout(VkDescriptorSetLayout globalSetLayout);
		void createPipeline(VkRenderPass renderPass);
		
		LveDevice& lveDevice;
		std::unique_ptr<LvePipeLine> lvePipeLine;
		VkPipelineLayout pipelineLayout;

	};
}