#pragma once
#include"lve_device.hpp"

#include <string>
#include <vector>
namespace lve {
	struct PiplineConfigInfo{
		PiplineConfigInfo(const PiplineConfigInfo&) = delete;
		PiplineConfigInfo& operator=(const PiplineConfigInfo) = delete;

		std::vector<VkVertexInputBindingDescription> bindingDescriptions{};
		std::vector<VkVertexInputAttributeDescription> attributeDescriptions{};
		VkPipelineViewportStateCreateInfo viewportInfo;
		VkPipelineInputAssemblyStateCreateInfo inputAssemblyInfo;
		VkPipelineRasterizationStateCreateInfo rasterizationInfo;
		VkPipelineMultisampleStateCreateInfo multisampleInfo;
		VkPipelineColorBlendAttachmentState colorBlendAttachment;
		VkPipelineColorBlendStateCreateInfo colorBlendInfo;
		VkPipelineDepthStencilStateCreateInfo depthStencilInfo;
		std::vector<VkDynamicState> dynamicStateEnables;
		VkPipelineDynamicStateCreateInfo dynamicStateInfo;
		VkPipelineLayout piplineLayout = nullptr;
		VkRenderPass renderPass = nullptr;
		uint32_t subpass = 0;
	};
	class LvePipeLine {
	public:
		LvePipeLine(LveDevice& device , const std::string& vertFilelepath, const std::string& fragFilelepath,const PiplineConfigInfo& configInfo);
		~LvePipeLine();
		LvePipeLine(const LvePipeLine&) = delete;
		LvePipeLine operator=(const LvePipeLine&) = delete;
		void bind(VkCommandBuffer commandBuffer);

		static void defaultPiplineConfigInfo(PiplineConfigInfo &configInfo);
	private:
		static std::vector<char> readFile(const std::string filepath);

		void craeteGraphicsPipline(const std::string& vertFilelepath, const std::string& fragFilelepath, const PiplineConfigInfo& configInfo);
		void createShaderModule(const std::vector<char>& code, VkShaderModule* shaderModel);

		LveDevice& lveDevice;
		VkPipeline graphicsPipeline; 
		VkShaderModule vertShaderModule;
		VkShaderModule fragShaderModule;

	};
}