
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>
#include <Message_Listener.hpp>
#include <Message.hpp>

#include <Rigid_Body_3D_Component.hpp>
#include <Vehicle_3D_Component.hpp>

using namespace Engine::Components;
using namespace Engine::Messages;

namespace Game
{

	class Tank_Controller : public Control_Component, public Message_Listener
	{
		int right = 0, left = 0, back = 0, front = 0, stop = 0;

		float increment_velocity = 400;
		float default_velocity = 200;
		float velocity = default_velocity;

		std::shared_ptr<Vehicle_3D_Component> vehicle;
		std::shared_ptr<Rigid_Body_3D_Component > rigid_body;


	private:

		void move_forwards();
		void move_backwards();
		void move_left();
		void move_only_left();
		void move_right();
		void move_only_right();


		void move();
		void stop_movement();

	public:

		void start
		(
			std::shared_ptr<Vehicle_3D_Component > given_vehicle,
			std::shared_ptr<Rigid_Body_3D_Component> given_rigid_body
		)
		{
			vehicle = given_vehicle;
			rigid_body = given_rigid_body;
		}

		void update(float deltaTime) override;
		void handle(const Message& message) override;
	};

}
