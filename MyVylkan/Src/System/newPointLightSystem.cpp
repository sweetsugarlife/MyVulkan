#include"newPointLightSystem.hpp"

#define GLM_FORCE_RADINS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include<glm/glm.hpp>
#include<glm/gtc/constants.hpp>
#include"../window/lve_camera.hpp"


#include"../window/lve_GameObject.hpp"

#include<stdexcept>
#include<array>
namespace lve {
	struct PointLightPushConstants
	{
		glm::vec4 position{};
		glm::vec4 color{};
		float radius;

	};

	PointLightSystem::PointLightSystem(LveDevice& device,VkRenderPass renderPass,VkDescriptorSetLayout globalSetLayout):lveDevice{device}
	{
		createPipelineLayout(globalSetLayout);
		createPipeline(renderPass);
	}
	PointLightSystem::~PointLightSystem()
	{
		vkDestroyPipelineLayout(lveDevice.device(), pipelineLayout, nullptr);
	}


	void PointLightSystem::updata(FrameInfo& frameInfo, GlobalUbo& ubo)
	{
		auto rotateLight = glm::rotate(
			glm::mat4(1.f),
			frameInfo.frameTime,
			{ 0.0f,-1.0f,0.0f });


		int LightIndex = 0;
		for (auto& kv : frameInfo.gameObjects) {
			auto& obj = kv.second;
			if (obj.pointLight == nullptr)continue;
			assert(LightIndex < MAX_LIGHT && "Point Lights exceed maximum specified");
			//
			obj.transform.translation = glm::vec3(rotateLight * glm::vec4(obj.transform.translation, 1.f));
			//
			ubo.pointLights[LightIndex].position = glm::vec4(obj.transform.translation, 1.f);
			ubo.pointLights[LightIndex].color = glm::vec4(obj.color, obj.pointLight->lightIntensity);
			LightIndex += 1;
		}
		ubo.numLights = LightIndex;
	}

	void PointLightSystem::render(FrameInfo& frameInfo)
	{
		lvePipeLine->bind(frameInfo.commandBuffer);

		vkCmdBindDescriptorSets(
			frameInfo.commandBuffer,
			VK_PIPELINE_BIND_POINT_GRAPHICS,
			pipelineLayout,
			0,
			1,
			&frameInfo.globalDescriptorSet,
			0,
			nullptr
		);
		for (auto& kv : frameInfo.gameObjects) {
			auto& obj = kv.second;
			if (obj.pointLight == nullptr)continue;


			PointLightPushConstants push{};
			push.position= glm::vec4(obj.transform.translation, 1.f);
			push.color= glm::vec4(obj.color, obj.pointLight->lightIntensity);
			push.radius = obj.transform.scale.x;
			vkCmdPushConstants(frameInfo.commandBuffer, pipelineLayout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(PointLightPushConstants), &push);
			vkCmdDraw(frameInfo.commandBuffer, 6, 1, 0, 0);
		}
	}

	void PointLightSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout)
	{
		VkPushConstantRange pushConstantRange{};
		pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
		pushConstantRange.offset = 0;
		pushConstantRange.size = sizeof(PointLightPushConstants);


		std::vector<VkDescriptorSetLayout> descriptforSetLayouts{globalSetLayout};

		VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
		pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
		pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptforSetLayouts.size());
		pipelineLayoutInfo.pSetLayouts = descriptforSetLayouts.data();
		pipelineLayoutInfo.pushConstantRangeCount = 1;
		pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
		if (vkCreatePipelineLayout(lveDevice.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS) {
			throw std::runtime_error("failed to create pipeline layout");
		}

	}
	void PointLightSystem::createPipeline(VkRenderPass renderPass)
	{
		assert(pipelineLayout != nullptr && "Cannot create pipeline before pipeline layout");


		PiplineConfigInfo pipelineConfig{};
		LvePipeLine::defaultPiplineConfigInfo(pipelineConfig);

		pipelineConfig.attributeDescriptions.clear();
		pipelineConfig.bindingDescriptions.clear();

		pipelineConfig.renderPass = renderPass;
		pipelineConfig.piplineLayout = pipelineLayout;
		lvePipeLine = std::make_unique<LvePipeLine>(lveDevice, "Src/shaders/point_Light.vert.spv", "Src/shaders/point_Light.frag.spv", pipelineConfig);
	}

}

