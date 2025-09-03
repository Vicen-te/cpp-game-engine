
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Revolute_Joint_2D_Component.hpp"
#include "../headers/Entity.hpp"
#include "../headers/Transform_Component.hpp"
#include <Box2D/Box2D.h>

namespace Engine
{

	namespace Components
	{
		Revolute_Joint_2D_Component::Revolute_Joint_2D_Component
		(
			std::shared_ptr<Rigid_Body_2D_Component> given_rb_a, 
			std::shared_ptr<Rigid_Body_2D_Component> given_rb_b,
			Vector2f given_anchor_a,
			Vector2f given_anchor_b
		)
		:
			joint(nullptr),
			rb_a(given_rb_a),
			rb_b(given_rb_b),
			anchor_a(given_anchor_a),
			anchor_b(given_anchor_b)
		{

		}

		void Revolute_Joint_2D_Component::set_joint(Joint* given_joint)
		{
			joint = given_joint;
		}

		void Revolute_Joint_2D_Component::enable_limits(bool enable)
		{
			joint->EnableLimit(enable);
		}

		void Revolute_Joint_2D_Component::set_limit_angles(float lower, float upper)
		{
			float degree_to_radian = (float)std::numbers::pi / 180;
			float lower_rad = lower * degree_to_radian;
			float upper_rad = upper * degree_to_radian;
			joint->SetLimits(lower_rad, upper_rad);
		}

		void Revolute_Joint_2D_Component::set_max_motor_torque(float torque)
		{
			joint->SetMaxMotorTorque(torque);
		}

		void Revolute_Joint_2D_Component::set_motor_speed(float speed)
		{
			joint->SetMotorSpeed(speed);
		}

		void Revolute_Joint_2D_Component::enable_motor(bool enable)
		{
			joint->EnableMotor(enable);
		}
	}

}