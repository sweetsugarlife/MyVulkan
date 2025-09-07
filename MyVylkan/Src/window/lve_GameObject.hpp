#pragma once
#include"lve_model.hpp"

#include<glm/gtc/matrix_transform.hpp>
#include<unordered_map>

#include<memory>

namespace lve {
	struct Transform2DComponent
	{
		glm::vec2 translation{};
		glm::vec2 scale{1.f, 1.f};
		float rotation;
		glm::mat2 mat2() {
			const float s = glm::sin(rotation);
			const float c = glm::cos(rotation);
			glm::mat2 rotMareix{ {c,s},{-s,c} };

			glm::mat2 scaleMat{ { scale.x,.0f }, { .0f,scale.y } };
			return rotMareix * scaleMat;
	}
	};
	struct TransformComponent
	{
		glm::vec3 translation{};
		glm::vec3 scale{ 1.f, 1.f ,1.f};
		glm::vec3 rotation;
		glm::mat4 mat4() ;
		glm::mat3 normalMatrix();

		
	};

	struct PointLightComponent
	{
		float lightIntensity = 1.0f;
	};
	class LveGameObject {

	public:
		using id_t = unsigned int;
		using Map = std::unordered_map<id_t, LveGameObject>;

		static LveGameObject createGameObject() {
			static id_t currentId = 0;
			return LveGameObject(currentId++);
		}

		static LveGameObject makePointLight(float intensity = 10.f, float radius = 0.1f, glm::vec3 color = glm::vec3(1.f));

		LveGameObject(const LveGameObject&) = delete;
		LveGameObject& operator=(const LveGameObject&) = delete;
		LveGameObject(LveGameObject&&) = default;
		LveGameObject& operator=(LveGameObject&&) = default;

		id_t getId() { return id; }

		glm::vec3 color{};
		TransformComponent transform{};

		std::shared_ptr<LveModel> model{};
		std::unique_ptr<PointLightComponent>pointLight = nullptr;
	private:
		LveGameObject(id_t objId) :id{ objId } {};
		id_t id;
	};
}