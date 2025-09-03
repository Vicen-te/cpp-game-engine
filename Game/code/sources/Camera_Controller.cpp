
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Camera_Controller.hpp"

#include <maths.hpp>

#include <iostream>
#include <string>
#include <Event.hpp>
#include <Transform_Component.hpp>


using namespace Engine::Events;
using namespace Engine::Math;


namespace Game
{

	void Camera_Controller::update(float deltaTime)
	{
		// wsad
		if (z)
		{
			float x_direction = sin(yaw);
			float y_direction = sin(pitch);
			float z_direction = cos(yaw);
			owner->get_component<Transform_Component>()->position += Vector3f(z * x_direction * velocity * deltaTime, y * -y_direction * velocity * deltaTime, z * z_direction * velocity * deltaTime);
		}
		if (x)
		{
			float x_direction = cos(yaw);
			float z_direction = -sin(yaw);
			owner->get_component<Transform_Component>()->position += Vector3f(x * x_direction * velocity * deltaTime, 0, x * z_direction * velocity * deltaTime);
		}

		// Up or Down
		if (q)
		{
			float y_direction = cos(pitch);
			owner->get_component<Transform_Component>()->position -= Vector3f(0, velocity * y_direction * deltaTime, 0);
		}
		if (e)
		{
			float y_direction = cos(pitch);
			owner->get_component<Transform_Component>()->position += Vector3f(0, velocity * y_direction * deltaTime, 0);
		}

		owner->get_component<Transform_Component>()->rotation = Vector3f(-pitch, yaw, 0);
	}

	void Camera_Controller::handle(const Message& message)
	{
		if (message.id == std::to_string(EventType::KEYDOWN))
		{
			if (not move)
			{
				z = 0;
				y = 0;
				x = 0;

				q = 0;
				e = 0;
				return;
			}

			if (!message.exists(std::to_string(EventType::KEYDOWN))) return;
			switch (message.get<int>(std::to_string(EventType::KEYDOWN)))
			{
				case Keyboard::KEY_W:
				{
					z = -1;
					y = 1;
					break;
				}
				case Keyboard::KEY_S:
				{
					z = 1;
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
				case Keyboard::KEY_Q:
				{
					q = 1;
					break;
				}
				case Keyboard::KEY_E:
				{
					e = 1;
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
					z = 0;
					break;
				}
				case Keyboard::KEY_A:
				case Keyboard::KEY_D:
				{
					x = 0;
					break;
				}
				case Keyboard::KEY_Q:
				{
					q = 0;
					break;
				}
				case Keyboard::KEY_E:
				{
					e = 0;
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
					if (not move)
					{
						yaw_difference = yaw_end - (sensibility * deltaX);
						pitch_difference = pitch_end - (sensibility * deltaY);
					}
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
					yaw_end = yaw;
					pitch_end = pitch;
					break;
				}
			}
		}
		else if (message.id == std::to_string(EventType::MOUSEMOTION))
		{
			deltaX = (float)message.get<float>("X");
			deltaY = -(float)message.get<float>("Y");

			if (not move) return;
			yaw = sensibility * deltaX + yaw_difference;
			pitch = sensibility * deltaY + pitch_difference;
		}
	}

}
