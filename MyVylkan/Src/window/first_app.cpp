#include"first_app.hpp"

#include"keyboard_move_controller.hpp"
#include"../System/simple_render_system.hpp"
#include"../System/newPointLightSystem.hpp"
#include"lve_camera.hpp"
#include"lve_buffer.hpp"
#include <thread>  
#include <chrono>  
#define GLM_FORCE_RADINS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include<glm/glm.hpp>
#include<glm/gtc/constants.hpp>
#include<numeric>
#include<stdexcept>
#include<array>
namespace lve {
	
	FirstApp::FirstApp()
	{
		globalPool = LveDescriptorPool::Builder(lveDevice).setMaxSets(LveSwapChain::MAX_FRAMES_IN_FLIGHT).addPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, LveSwapChain::MAX_FRAMES_IN_FLIGHT).build();
		loadGameObject();
	}
	FirstApp::~FirstApp(){}

	void FirstApp::run()
	{
		std::vector<std::unique_ptr<LveBuffer>> uboBuffers(LveSwapChain::MAX_FRAMES_IN_FLIGHT);
		for (int i = 0; i < uboBuffers.size(); i++) 
		{
			uboBuffers[i] = std::make_unique<LveBuffer>
				(
					lveDevice,
					sizeof(GlobalUbo),
					1,
					VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
					VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT 
				);
			uboBuffers[i]->map();
		}

		auto globalSetLayout = LveDescriptorSetLayout::Builder(lveDevice).addBinding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_ALL_GRAPHICS).build();

		std::vector<VkDescriptorSet> globalDescriptorSets(LveSwapChain::MAX_FRAMES_IN_FLIGHT);
		for (int i = 0; i < globalDescriptorSets.size(); i++) {
			auto bufferInfo = uboBuffers[i]->descriptorInfo();
			LveDescriptorWriter(*globalSetLayout, *globalPool).writeBuffer(0, &bufferInfo).build(globalDescriptorSets[i]);
		}

		SimpleRenderSystem simpleRenderSystem{ lveDevice,lveRenderer.getSwapChainRenderPass() ,globalSetLayout->getDescriptorSetLayout()};
		PointLightSystem simplePointLightSystem{ lveDevice,lveRenderer.getSwapChainRenderPass() ,globalSetLayout->getDescriptorSetLayout()};
        LveCamera camera{};
        //camera.setViewDirection(glm::vec3(0.f), glm::vec3(0.5f, 0.f, 1.f));
        //camera.setViewTarget(glm::vec3(-1.f, -2.f, 2.f), glm::vec3(0.f, 0.f, 2.5f));
		
        auto viewerObject = LveGameObject::createGameObject();
		viewerObject.transform.translation.z = -2.5f;
        KeyboardMovementController cameraController{};

        auto currentTime = std::chrono::high_resolution_clock::now();
        

        while (!lveWindow.shouldColse())
		{
			glfwPollEvents();

            auto newTime= std::chrono::high_resolution_clock::now();
            float frameTime = std::chrono::duration<float, std::chrono::seconds::period>(newTime - currentTime).count();
            currentTime = newTime;

            frameTime = glm::min(frameTime, MAX_FRAME_TIME);

            cameraController.moveInPlaneXZ(lveWindow.getGLFWwindow(), frameTime, viewerObject);
            camera.setViewYXZ(viewerObject.transform.translation, viewerObject.transform.rotation);
            float aspect = lveRenderer.getAspectRadio();
            //DONOT DESTORY
            //camera.setOrthgraphicProjection(-aspect, aspect, -1, 1, -1, 1);
            camera.setPerspectiveProjection(glm::radians(50.0f), aspect, 0.1f, 100.f);


			if (auto commandBuffer = lveRenderer.beginFrame()) {
				int frameIndex = lveRenderer.getFrameIndex();
				FrameInfo framinfo{
					frameIndex,
					frameTime,
					commandBuffer,
					camera,
					globalDescriptorSets[frameIndex],
					gameObjects
				};
				//
				GlobalUbo ubo{};
				ubo.projection = camera.getProjection() ;
				ubo.view = camera.getMartix();
				simplePointLightSystem.updata(framinfo, ubo);
				uboBuffers[frameIndex]->writeToBuffer(&ubo);
				uboBuffers[frameIndex]->flush();
				
				//

				lveRenderer.beginSwapChainRenderPass(commandBuffer);
				simpleRenderSystem.renderGameObjects(framinfo);
				simplePointLightSystem.render(framinfo);
				lveRenderer.endSwapChainRenderPass(commandBuffer);
				lveRenderer.enfFrame();
			}
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
		}
		vkDeviceWaitIdle(lveDevice.device());
	}

	void FirstApp::loadGameObject()
	{
		std::shared_ptr<LveModel> lveModel = LveModel::createModelFromFile(lveDevice, "E:\\Code\\Source\\repos\\MyVylkan\\model/flat_vase.obj");
        auto gameObj = LveGameObject::createGameObject();
        gameObj.model=lveModel;
        gameObj.transform.translation = { .5f,.5f,0.0f };
        gameObj.transform.scale = { 3.0f,1.5f,3.0f };
        gameObjects.emplace(gameObj.getId(), std::move(gameObj));

		std::shared_ptr<LveModel> lveModel2 = LveModel::createModelFromFile(lveDevice, "E:\\Code\\Source\\repos\\MyVylkan\\model/smooth_vase.obj");
		auto gameObj2 = LveGameObject::createGameObject();
		gameObj2.model = lveModel2;
		gameObj2.transform.translation = { -.5f,.5f,0.0f };
		gameObj2.transform.scale = { 3.0f,1.5f,3.0f };
		gameObjects.emplace(gameObj2.getId(), std::move(gameObj2));


		std::shared_ptr<LveModel> lveModel3 = LveModel::createModelFromFile(lveDevice, "E:\\Code\\Source\\repos\\MyVylkan\\model/quad.obj");
		auto floar = LveGameObject::createGameObject();
		floar.model = lveModel3;
		floar.transform.translation = { 0.0f,.5f,0.0f };
		floar.transform.scale = { 3.0f,1.f,3.0f };
		gameObjects.emplace(floar.getId(), std::move(floar));

		{
			
		}

		std::vector<glm::vec3> lightColor{
			{1.0f,0.1f,0.1f},
			{0.1f,0.1f,1.0f},
			{0.1f,1.0f,0.1f},
			{1.0f,1.0f,0.1f},
			{0.1f,1.0f,1.0f},
			{1.0f,1.0f,1.0f},
		};
		for (int i = 0; i < lightColor.size(); i++) {
			auto pointLight = LveGameObject::makePointLight(0.2f);
			pointLight.color = lightColor[i];
			
			auto rotateLight = glm::rotate(glm::mat4(1.f),
				(i * glm::two_pi<float>()) / lightColor.size(),
				{ 0.0f,-1.0f,0.0f });

			pointLight.transform.translation = glm::vec3(rotateLight * glm::vec4(-1.f, -1.f, -1.f, 1.f));
			gameObjects.emplace(pointLight.getId(), std::move(pointLight));

		}
	}

}

