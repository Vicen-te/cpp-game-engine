
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Dispenser.hpp"

namespace Game
{
	void Dispenser::on_trigger_enter_2d(Body_2D* other_body)
	{
		if (other_body->get_owner_id() != "car" || once) return;
		once = true;

		dispenser_revolute_joint->set_motor_speed(-1);
		dispenser_revolute_joint->set_limit_angles(-100.f, 0.f);
		dispenser_revolute_joint->enable_limits(true);

		// go to next check point;
		lift_controller->set_checkpoint(0);
	}
	void Dispenser::on_trigger_exit_2d(Body_2D* other_body)
	{
		once = false;
	}
}
