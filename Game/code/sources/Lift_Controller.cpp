
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Lift_Controller.hpp"
#include <Entity.hpp>

namespace Game
{
	void Lift_Controller::start(std::shared_ptr<Rigid_Body_2D_Component> given_lift_rigid_body, Vector3f given_first_check_point, Vector3f given_second_check_point)
	{
		transform = owner->get_component<Transform_Component>();

		lift_rigid_body = given_lift_rigid_body;

		checkpoints.push_back(given_first_check_point);
		checkpoints.push_back(given_second_check_point);
	}

	void Lift_Controller::update(float deltaTime)
	{
		// stop
		if (move && transform->get_position().y < checkpoints[actual_checkpoint].y)
		{
			move = false;
			lift_rigid_body->set_linear_velocity(velocity);
		}

		if (actual_checkpoint >= 0 && transform->get_position().y >= checkpoints[actual_checkpoint].y)
		{
			lift_rigid_body->set_linear_velocity(Vector2f(0));
			lift_rigid_body->set_position(checkpoints[actual_checkpoint]);
		}
	}
}
