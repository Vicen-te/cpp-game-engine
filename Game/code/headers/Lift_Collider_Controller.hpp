
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>
#include "Lift_Controller.hpp"

using namespace Engine::Scripts;
using namespace Engine::Components;

namespace Game
{

	class Lift_Collider_Controller : public Control_Component
	{
		std::shared_ptr<Lift_Controller> lift_controller;
		bool once = false;
		float timer = 5.f;

	public:

		void start(std::shared_ptr<Lift_Controller> given_lift_controller)
		{
			lift_controller = given_lift_controller;
		}

		void update(float deltaTime) override;

		void on_trigger_enter_2d(Body_2D* other_body) override;
	};

}
