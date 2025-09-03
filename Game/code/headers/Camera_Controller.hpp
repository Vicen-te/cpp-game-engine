
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>
#include <Message_Listener.hpp>
#include <Message.hpp>
#include <Entity.hpp>

using namespace Engine::Scripts;
using namespace Engine::Components;
using namespace Engine::Messages;

namespace Game
{

	class Camera_Controller : public Control_Component, public Message_Listener
	{

		float x = 0.f, y = 0.f, z = 0.f;
		float q = 0.f, e = 0.f;

		float pitch = 0.f, yaw = 0.f;

		float deltaX, deltaY;
		float yaw_difference = 0.f, yaw_end = 0.f;
		float pitch_difference = 0.f, pitch_end = 0.f;
		float sensibility = 0.01f;
		bool move = false;

		float increment_velocity = 3;
		float default_velocity = 1;
		float velocity = default_velocity;

	public:

		void update(float deltaTime) override;
		void handle(const Message& message) override;

		inline void start()
		{
			yaw = pitch_difference = yaw_end = owner->get_component<Transform_Component>()->rotation.y;
			pitch = yaw_difference = pitch_end = owner->get_component<Transform_Component>()->rotation.x;
		}

	};

}
