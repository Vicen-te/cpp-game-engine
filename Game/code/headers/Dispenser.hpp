
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>

#include <Rigid_Body_2D_Component.hpp>
#include <Revolute_Joint_2D_Component.hpp>
#include "Lift_Controller.hpp"

using namespace Engine::Scripts;
using namespace Engine::Components;

namespace Game
{

	class Dispenser : public Control_Component
	{

		std::shared_ptr<Revolute_Joint_2D_Component> dispenser_revolute_joint;
		std::shared_ptr<Lift_Controller> lift_controller;

		bool once;

	public:
		void start
		(
			std::shared_ptr<Revolute_Joint_2D_Component> given_dispenser_revolute_joint,
			std::shared_ptr<Lift_Controller> given_lift_controller
		)
		{
			dispenser_revolute_joint = given_dispenser_revolute_joint;
			lift_controller = given_lift_controller;

			dispenser_revolute_joint->set_max_motor_torque(100000);
			dispenser_revolute_joint->set_motor_speed(0);
			dispenser_revolute_joint->enable_motor(true);
		}

		void on_trigger_enter_2d(Body_2D* other_body) override;
		void on_trigger_exit_2d(Body_2D* other_body) override;
	};

}
