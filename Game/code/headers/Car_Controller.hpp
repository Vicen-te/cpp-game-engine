
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>
#include <Message_Listener.hpp>
#include <Message.hpp>

#include <Rigid_Body_2D_Component.hpp>
#include <Revolute_Joint_2D_Component.hpp>

using namespace Engine::Components;
using namespace Engine::Messages;

namespace Game
{

	class Car_Controller : public Control_Component, public Message_Listener
	{
	private:

		int right = 0, left = 0, stop = 0, basket = 0;

		float increment_velocity = 30;
		float default_velocity = 10;
		float velocity = default_velocity;

		std::shared_ptr<Rigid_Body_2D_Component > rigid_body;
		std::vector<std::shared_ptr<Revolute_Joint_2D_Component>> revolute_joints;
		std::shared_ptr<Revolute_Joint_2D_Component> basket_joint;

	private:

		void move();
		void stop_movement();

		void move_basket();
		void move_basket_to_initial();

	public:

		void start
		(
			std::shared_ptr<Rigid_Body_2D_Component> given_rigid_body,
			std::vector<std::shared_ptr<Revolute_Joint_2D_Component>> given_revolute_joints,
			std::shared_ptr<Revolute_Joint_2D_Component > given_basket_joint
		)
		{
			rigid_body = given_rigid_body;
			revolute_joints = given_revolute_joints;
			basket_joint = given_basket_joint;

			basket_joint->set_max_motor_torque(50);
			basket_joint->enable_motor(true);

			basket_joint->set_limit_angles(0, 100);
			basket_joint->enable_limits(true);

			for (auto& joint : revolute_joints)
			{
				joint->set_max_motor_torque(50);
				joint->enable_motor(true);
			}
		}

		void update(float deltaTime) override;
		void handle(const Message& message) override;
	};

}
