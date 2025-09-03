
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

// Headers
// C++
#include <memory>
#include <cstdlib>
#include <ctime>

// Engine
#include <Control_Component.hpp>
#include <Sound_Component.hpp>

using namespace Engine::Components;


namespace Game
{

	class Robot_Controller : public Control_Component
	{
	private:
		float velocity = 5.f;
		glm::vec2 direction = glm::vec2(1);
		std::shared_ptr< Sound_Component > warning_sound;

		float max = 0.2f, min = -0.2f;
		float variance = 0.f;

	private:
		void update_position(float deltaTime);
		void random_variance();

	public:

		inline void start(std::shared_ptr< Sound_Component > given_warning_sound)
		{
			std::srand((unsigned)std::time(0));
			warning_sound = given_warning_sound;
		}

		void update(float deltaTime) override;
		void on_collision(Collider* other_collider) override;
	};

}
