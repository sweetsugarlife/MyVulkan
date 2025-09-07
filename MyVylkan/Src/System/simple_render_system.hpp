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
class SimpleRenderSystem {
 public:
  SimpleRenderSystem(
      LveDevice &device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout);
  ~SimpleRenderSystem();

  SimpleRenderSystem(const SimpleRenderSystem &) = delete;
  SimpleRenderSystem &operator=(const SimpleRenderSystem &) = delete;

  void renderGameObjects(FrameInfo &frameInfo);

 private:
  void createPipelineLayout(VkDescriptorSetLayout globalSetLayout);
  void createPipeline(VkRenderPass renderPass);

  LveDevice &lveDevice;

  std::unique_ptr<LvePipeLine> lvePipeline;
  VkPipelineLayout pipelineLayout;
};
}  // namespace lve
