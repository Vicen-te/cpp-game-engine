
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>
#include <Transform_Component.hpp>
#include <Entity.hpp>


using namespace Engine::Components;


namespace Game
{

	struct Number_Controller : public Control_Component
	{

		void update(float deltaTime) override // T: frame duration (cronometraje)
		{
			owner->get_component<Transform_Component>()->rotation.y -= 1.f * deltaTime;
		}

	};

}
