
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Player_Controller.hpp"

#include <maths.hpp>
#include <Event.hpp>
#include <Entity.hpp>
#include <Transform_Component.hpp>


using namespace Engine::Events;
using namespace Engine::Math;

namespace Game
{

	float Player_Controller::get_yaw()
	{
		if (camera_arm_component != nullptr) return camera_arm_component->get_yaw();
		return 0.0f;
	}

	void Player_Controller::update(float deltaTime)
	{
		// Position
		if (z)
		{
			float yaw = get_yaw();
			float x_direction = sin(yaw);
			float z_direction = cos(yaw);
			owner->get_component<Transform_Component>()->position += Vector3f(z * x_direction * velocity * deltaTime, 0, z * z_direction * velocity * deltaTime);
		}
		if (x)
		{
			float yaw = get_yaw();
			float x_direction = cos(yaw);
			float z_direction = -sin(yaw);
			owner->get_component<Transform_Component>()->position += Vector3f(x * x_direction * velocity * deltaTime, 0, x * z_direction * velocity * deltaTime);
		}
	}

	void Player_Controller::handle(const Message& message)
	{
		if (message.id == std::to_string(EventType::KEYDOWN))
		{
			if (message.exists("Forward"))
			{
				z = message.get<int>("Forward");
			}

			if (message.exists("Right"))
			{
				x = message.get<int>("Right");
			}

			if (message.exists("Run"))
			{
				velocity = increment_velocity;
			}
		}
		else if (message.id == std::to_string(EventType::KEYUP))
		{
			if (message.exists("Forward"))
			{
				z = message.get<int>("Forward");
			}

			if (message.exists("Right"))
			{
				x = message.get<int>("Right");
			}

			if (message.exists("Run"))
			{
				velocity = default_velocity;
			}
		}
	}

	void Player_Controller::set_camera_arm(CameraArm_Controller* given_camera_arm_component)
	{
		camera_arm_component = given_camera_arm_component;
	}

}
