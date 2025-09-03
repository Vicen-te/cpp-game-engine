
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>

#include <Rigid_Body_2D_Component.hpp>

using namespace Engine::Scripts;
using namespace Engine::Components;

namespace Game
{

	class Limits_2D : public Control_Component
	{
		std::shared_ptr<Rigid_Body_2D_Component> car_rb;
		std::shared_ptr<Rigid_Body_2D_Component> wheel1_rb;
		std::shared_ptr<Rigid_Body_2D_Component> wheel2_rb;
		std::shared_ptr<Rigid_Body_2D_Component> basket_rb;

		Vector3f car_start_position;
		Vector3f wheel1_start_position;
		Vector3f wheel2_start_position;
		Vector3f basket_start_position;

	public:

		void start
		(
			std::shared_ptr<Rigid_Body_2D_Component> given_car_rb,
			std::shared_ptr<Rigid_Body_2D_Component> given_wheel1_rb,
			std::shared_ptr<Rigid_Body_2D_Component> given_wheel2_rb,
			std::shared_ptr<Rigid_Body_2D_Component> given_basket_rb,
			Vector3f given_car_start_position,
			Vector3f given_wheel1_start_position,
			Vector3f given_wheel2_start_position,
			Vector3f given_basket_start_position
		)
		{
			car_rb = given_car_rb;
			wheel1_rb = given_wheel1_rb;
			wheel2_rb = given_wheel2_rb;
			basket_rb = given_basket_rb;

			car_start_position = given_car_start_position,
			wheel1_start_position = given_wheel1_start_position;
			wheel2_start_position = given_wheel2_start_position;
			basket_start_position = given_basket_start_position;
		}

		void on_trigger_enter_2d(Body_2D* other_body) override;
	};

}
