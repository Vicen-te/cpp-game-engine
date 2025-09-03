
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Car_Controller.hpp"

#include <maths.hpp>
#include <Event.hpp>
#include <Entity.hpp>
#include <Transform_Component.hpp>


using namespace Engine::Events;
using namespace Engine::Math;

namespace Game
{
	void Car_Controller::stop_movement()
	{
		for (auto& joint : revolute_joints)
		{
			joint->set_motor_speed(0);
		}
	}

	void Car_Controller::move()
	{
		for (auto& joint : revolute_joints)
		{
			joint->set_motor_speed(velocity * (left - right));
		}
	}

	void Car_Controller::move_basket()
	{
		basket_joint->set_motor_speed(5.f);
	}

	void Car_Controller::move_basket_to_initial()
	{
		basket_joint->set_motor_speed(-5.f);
	}


	void Car_Controller::update(float deltaTime)
	{
		if (stop)
		{
			stop_movement();
		}
		else
		{
			if (left || right)
			{
				move();
			}
			else
			{
				stop_movement();
			}
		}

		if (basket)
		{
			move_basket();
		}
		else
		{
			move_basket_to_initial();
		}
	}

	void Car_Controller::handle(const Message& message)
	{
		if (message.id == std::to_string(EventType::KEYDOWN))
		{
			switch (message.get<int>(std::to_string(EventType::KEYDOWN)))
			{
				case Keyboard::KEY_SPACE:
				{
					stop = 1;
					break;
				}
				case Keyboard::KEY_A:
				{
					left = 1;
					break;
				}
				case Keyboard::KEY_D:
				{
					right = 1;
					break;
				}
				case Keyboard::KEY_LSHIFT:
				{
					velocity = increment_velocity;
					break;
				}
				case Keyboard::KEY_R:
				{
					basket = 1;
					break;
				}
			}
		}
		else if (message.id == std::to_string(EventType::KEYUP))
		{
			if (!message.exists(std::to_string(EventType::KEYUP))) return;
			switch (message.get<int>(std::to_string(EventType::KEYUP)))
			{
				case Keyboard::KEY_SPACE:
				{
					stop = 0;
					break;
				}
				case Keyboard::KEY_A:
				{
					left = 0;
					break;
				}
				case Keyboard::KEY_D:
				{
					right = 0;
					break;
				}
				case Keyboard::KEY_LSHIFT:
				{
					velocity = default_velocity;
					break;
				}
				case Keyboard::KEY_R:
				{
					basket = 0;
					break;
				}
			}
		}
	}
}
