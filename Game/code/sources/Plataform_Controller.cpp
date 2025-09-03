
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Plataform_Controller.hpp"

#include <maths.hpp>
#include <Event.hpp>
#include <Entity.hpp>
#include <Transform_Component.hpp>


using namespace Engine::Events;
using namespace Engine::Math;

namespace Game
{
	void Plataform_Controller::rest_wait_time()
	{
		current_wait_time = wait_time;
	}

	void Plataform_Controller::change_direciton()
	{
		direction = -direction;
	}

	float Plataform_Controller::lerp_position(float start_value, float final_value, float deltaTime)
	{
		return start_value * (1.0f - deltaTime) + final_value * deltaTime;
	}

	void Plataform_Controller::move(float deltaTime)
	{
		progression += direction * velocity * deltaTime;
		progression = std::clamp(progression, 0.0f, 1.0f);

		Vector3f actual_position = rigid_body->get_position();

		float actual_z = lerp_position(start_position.z, final_position.z, progression);
		rigid_body->set_position(Vector3f(start_position.x, start_position.y, actual_z));
		rigid_body->set_rotation_radians(Vector3f(0));
	
		if (progression == 0 || progression == 1)
		{
			current_wait_time -= deltaTime;
			 
			if (current_wait_time < 0)
			{
				rest_wait_time();
				change_direciton();
			}
		}
	}

	void Plataform_Controller::update(float deltaTime)
	{
		move(deltaTime); 

		rigid_body->set_linear_velocity(Vector3f(0));
		rigid_body->set_angular_velocity(Vector3f(0));
	}
}