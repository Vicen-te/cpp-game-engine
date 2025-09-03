
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>
#include <Message_Listener.hpp>
#include <Message.hpp>
#include <Maths.hpp>

#include <Rigid_Body_3D_Component.hpp>
#include <Generic_Constraint_3D_Component.hpp>

#include "CameraArm_Controller.hpp"

using namespace Engine::Components;
using namespace Engine::Messages;
using namespace Engine::Math;


namespace Game
{

	class Cannon_Controller : public Control_Component, public Message_Listener
	{
		std::shared_ptr<Rigid_Body_3D_Component > cannon_rigid_body;
		std::shared_ptr<Rigid_Body_3D_Component > tank_rigid_body;
		std::shared_ptr<Generic_Constraint_3D_Component > constraint;
		std::shared_ptr<CameraArm_Controller> camera_arm_controller;

		Vector3f upper_limit_rotation, lower_limit_rotation;

		std::vector<std::shared_ptr<Rigid_Body_3D_Component>> cannon_balls;

		int cannon_ball_index = 0;
		int cannon_ball_start_index = 0;

		Vector3f shoot_rotation;

		bool shoot;

		float shoot_force = 100;

	private:
		
		void create_rb();
		void shoot_ball();

		void move();
		void limit_rotation(Vector3f& rotation);

	public:

		void start
		(
			Vector3f given_upper_limit_rotation, 
			Vector3f given_lower_limit_rotation,
			std::shared_ptr<Rigid_Body_3D_Component> given_cannon_rigid_body,
			std::shared_ptr<Rigid_Body_3D_Component> given_tank_rigid_body,
			std::shared_ptr<CameraArm_Controller> given_camera_arm_controller,
			std::vector<std::shared_ptr<Rigid_Body_3D_Component>> given_cannon_balls
		)
		{
			upper_limit_rotation = given_upper_limit_rotation;
			lower_limit_rotation = given_lower_limit_rotation;

			cannon_rigid_body = given_cannon_rigid_body;
			tank_rigid_body = given_tank_rigid_body;
			camera_arm_controller = given_camera_arm_controller;

			cannon_rigid_body->set_angular_velocity(Vector3f(0.0f, 0.0f, 0.0f));

			cannon_balls = given_cannon_balls;

			for (auto& ball : cannon_balls)
			{
				ball->set_position(Vector3f(0, -1000.f, 0));
			}
		}

		void update(float deltaTime) override;
		void handle(const Message& message) override;
	};

}
