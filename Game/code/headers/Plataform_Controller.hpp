
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>
#include <Message_Listener.hpp>
#include <Message.hpp>

#include <Rigid_Body_3D_Component.hpp>
#include <maths.hpp>

using namespace Engine::Components;
using namespace Engine::Messages;
using namespace Engine::Math;

namespace Game
{

	class Plataform_Controller : public Control_Component
	{
		std::shared_ptr<Rigid_Body_3D_Component> rigid_body;
		Vector3f initial_position;

		Vector3f start_position;
		Vector3f final_position;

		float velocity = 0.1f;

		float direction = -1.f;
		float progression = 0.f;
		float upper_limit = 5.f;
		float lower_limit = 0.f;

		float wait_time = 5.f;
		float current_wait_time = 0.f;

	private:

		void rest_wait_time();
		void change_direciton();
		float lerp_position(float start_value, float final_value, float deltaTime);

		void move(float deltaTime);

	public:

		void start 
		(
			std::shared_ptr<Rigid_Body_3D_Component> given_rigid_body, 
			Vector3f given_start_position, 
			Vector3f given_final_position
		)
		{
			rigid_body = given_rigid_body;
			initial_position = rigid_body->get_position();

			start_position = Vector3f(initial_position.x + given_start_position.x, initial_position.y + given_start_position.y, initial_position.z + given_start_position.z);
			final_position = Vector3f(initial_position.x + given_final_position.x, initial_position.y + given_final_position.y, initial_position.z + given_final_position.z);

			rest_wait_time();
		}

		void update(float deltaTime) override;
	};

}
