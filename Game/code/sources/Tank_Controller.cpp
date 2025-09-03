
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Tank_Controller.hpp"

#include <maths.hpp>
#include <Event.hpp>
#include <Entity.hpp>
#include <Transform_Component.hpp>


using namespace Engine::Events;
using namespace Engine::Math;

namespace Game
{
	void Tank_Controller::move_forwards()
	{
		vehicle->set_engine_force(velocity);
		vehicle->active_engine();
	}

	void Tank_Controller::move_backwards()
	{
		vehicle->set_engine_force(-velocity);
		vehicle->active_engine();
	}

	void Tank_Controller::move_left()
	{
		float steer_angle = (float)pi / 4;

		if (back)
		{
			vehicle->set_steer_angle_wheels(steer_angle, steer_angle, 0, 0);
			move_backwards();
		}
		else
		{
			vehicle->set_steer_angle_wheels(steer_angle, steer_angle, 0, 0);
			move_forwards();
		}
	}

	void Tank_Controller::move_only_left()
	{
		float steer_angle = (float)pi / 2;
		vehicle->set_steer_angle_wheels(steer_angle, steer_angle, -steer_angle, -steer_angle);
		vehicle->set_engine_force(1000);
		vehicle->active_engine();
	}

	void Tank_Controller::move_right()
	{
		float steer_angle = (float)pi / 4;

		if (back)
		{
			vehicle->set_steer_angle_wheels(0, 0, steer_angle, steer_angle);
			move_backwards();
		}
		else
		{
			vehicle->set_steer_angle_wheels(0, 0, steer_angle, steer_angle);
			move_forwards();
		}
	}

	void Tank_Controller::move_only_right()
	{
		float steer_angle = (float)pi / 2;
		vehicle->set_steer_angle_wheels(-steer_angle, -steer_angle, steer_angle, steer_angle);
		vehicle->set_engine_force(1000);
		vehicle->active_engine();
	}

	void Tank_Controller::move()
	{
		if (stop)
		{
			stop_movement();
			return;
		}

		if (back)
		{
			move_backwards();
		}
		else if (front)
		{
			move_forwards();
		}
		else
		{
			stop_movement();
		}


		if (left)
		{
			if (back || front)	move_left();
			else				move_only_left();
		}
		else if (right)
		{
			if (back || front)	move_right();
			else				move_only_right();
		}
		else
		{
			vehicle->set_steer_angle_wheels(0);
		}
	}

	void Tank_Controller::stop_movement()
	{
		vehicle->stop_engine();
	}

	void Tank_Controller::update(float deltaTime)
	{
		move();
	}

	void Tank_Controller::handle(const Message& message)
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
				case Keyboard::KEY_W:
				{
					front = 1;
					break;
				}
				case Keyboard::KEY_S:
				{
					back = 1;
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
				case Keyboard::KEY_W:
				{
					front = 0;
					break;
				}
				case Keyboard::KEY_S:
				{
					back = 0;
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
			}
		}
	}
}
