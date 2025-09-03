
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Camera_Controller2D.hpp"

#include <maths.hpp>

#include <iostream>
#include <string>
#include <Event.hpp>
#include <Transform_Component.hpp>


using namespace Engine::Events;
using namespace Engine::Math;


namespace Game
{

	void Camera_Controller2D::update(float deltaTime)
	{
		// wsad
		if (y)
		{
			float y_direction = cos(pitch);
			owner->get_component<Transform_Component>()->position += Vector3f(0, y * y_direction * velocity * deltaTime, 0);
		}
		if (x)
		{
			float x_direction = cos(yaw);
			float z_direction = -sin(yaw);
			owner->get_component<Transform_Component>()->position += Vector3f(x * x_direction * velocity * deltaTime, 0, x * z_direction * velocity * deltaTime);
		}
	}

	void Camera_Controller2D::handle(const Message& message)
	{
		if (message.id == std::to_string(EventType::KEYDOWN))
		{
			if (not move)
			{
				y = 0;
				x = 0;
				return;
			}

			if (!message.exists(std::to_string(EventType::KEYDOWN))) return;
			switch (message.get<int>(std::to_string(EventType::KEYDOWN)))
			{
				case Keyboard::KEY_W:
				{
					y = 1;
					break;
				}
				case Keyboard::KEY_S:
				{
					y = -1;
					break;
				}
				case Keyboard::KEY_A:
				{
					x = -1;
					break;
				}
				case Keyboard::KEY_D:
				{
					x = 1;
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
				case Keyboard::KEY_W:
				case Keyboard::KEY_S:
				{
					y = 0;
					break;
				}
				case Keyboard::KEY_A:
				case Keyboard::KEY_D:
				{
					x = 0;
					break;
				}
				case Keyboard::KEY_LSHIFT:
				{
					velocity = default_velocity;
					break;
				}
			}
		}
		else if (message.id == std::to_string(EventType::MOUSEBUTTONDOWN))
		{
			switch (message.get<int>(std::to_string(EventType::MOUSEBUTTONDOWN)))
			{
				case MouseButton::BUTTON_RIGHT:
				{
					move = true;
					break;
				}
			}
		}
		else if (message.id == std::to_string(EventType::MOUSEBUTTONUP))
		{
			switch (message.get<int>(std::to_string(EventType::MOUSEBUTTONUP)))
			{
				case MouseButton::BUTTON_RIGHT:
				{
					move = false;
					break;
				}
			}
		}
	}

}
