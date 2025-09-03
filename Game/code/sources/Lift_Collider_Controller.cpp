
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Lift_Collider_Controller.hpp"

namespace Game
{
	void Lift_Collider_Controller::update(float deltaTime)
	{
		if (!once) return;
		timer -= deltaTime;

		if (timer < 0)
		{
			once = false;
			// go to next check_point;
			lift_controller->set_checkpoint(1);
		}
	}

	void Lift_Collider_Controller::on_trigger_enter_2d(Body_2D* other_body)
	{
		bool car_component = other_body->get_owner_id() == "car" || other_body->get_owner_id() == "basket";
		if (!car_component || once || lift_controller->get_checkpoint() != 0) return;
		once = true;
	}
}
