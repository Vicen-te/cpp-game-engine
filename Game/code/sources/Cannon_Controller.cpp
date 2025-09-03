
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Cannon_Controller.hpp"

#include <maths.hpp>
#include <Event.hpp>
#include <Transform_Component.hpp>
#include <Entity.hpp>


using namespace Engine::Events;
using namespace Engine::Math;

namespace Game
{
	void Cannon_Controller::move()
	{
		float yaw = camera_arm_controller->get_yaw();
		float pitch = camera_arm_controller->get_pitch();
		
		Vector3f tank_rotation = tank_rigid_body->get_precise_rotation();

		float pi = (float)Engine::Math::pi;

		yaw += pi;
		if(yaw > pi) yaw -= pi*2;

		pitch -= pi / 5;

		Vector3f rotation = Vector3f(pitch, yaw, 0);
		limit_rotation(rotation);

		rotation.y += tank_rotation.y;

		cannon_rigid_body->set_rotation_radians(rotation);


		// shoot values
		shoot_rotation = rotation;
		shoot_rotation.y -= pi/2;


		//printf("yaw: %f, pitch: %f, rotation.y: %f, tank_rotation.y: %f\n", yaw, pitch, rotation.y, tank_rotation.y);
	}

	void Cannon_Controller::limit_rotation(Vector3f& rotation)
	{
		// x axis
		if (rotation.x > upper_limit_rotation.x)      rotation.x = upper_limit_rotation.x;
		else if (rotation.x < lower_limit_rotation.x) rotation.x = lower_limit_rotation.x;

		// y axis
		if (rotation.y > upper_limit_rotation.y)      rotation.y = upper_limit_rotation.y;
		else if (rotation.y < lower_limit_rotation.y) rotation.y = lower_limit_rotation.y;

		// z axis
		if (rotation.z > upper_limit_rotation.z)      rotation.z = upper_limit_rotation.z;
		else if (rotation.z < lower_limit_rotation.z) rotation.z = lower_limit_rotation.z;
	}


	void Cannon_Controller::update(float deltaTime)
	{
		move();

		if (shoot)
		{
			shoot = false;
			shoot_ball();
		}
	}

	void Cannon_Controller::create_rb()
	{
		std::shared_ptr<Sphere_3D_Shape> cannon_ball_shape = std::make_shared<Sphere_3D_Shape>();
		cannon_ball_shape->mass = 20.0f;
		cannon_ball_shape->radius = 0.1f;

		cannon_balls[cannon_ball_start_index]->set_mass(20.f);
		cannon_balls[cannon_ball_start_index]->set_type(Rigid_Body_3D_Component::Type::Dynamic);
		cannon_balls[cannon_ball_start_index]->create_shape(cannon_ball_shape);
	}

	void Cannon_Controller::shoot_ball()
	{
		if (cannon_ball_start_index < cannon_balls.size())
		{
			create_rb();
			++cannon_ball_start_index;
		}

		int index = cannon_ball_index++ % (cannon_balls.size() - 1);

		float radius = 5.f;

		float angle = -shoot_rotation.y;
		float y_angle = -shoot_rotation.x;

		Vector3f spawn_position;

		spawn_position.x = cannon_rigid_body->get_position().x + radius * cos(y_angle) * cos(angle);
		spawn_position.z = cannon_rigid_body->get_position().z + radius * cos(y_angle) * sin(angle);
		spawn_position.y = cannon_rigid_body->get_position().y + radius * sin(y_angle);

		cannon_balls[index]->clear_forces();
		cannon_balls[index]->set_position(Vector3f(spawn_position.x, spawn_position.y, spawn_position.z));

		Vector3f direction = Vector3f
		(
			spawn_position.x - cannon_rigid_body->get_position().x,
			spawn_position.y - cannon_rigid_body->get_position().y,
			spawn_position.z - cannon_rigid_body->get_position().z
		);

		direction.x *= shoot_force;
		direction.y *= shoot_force;
		direction.z *= shoot_force;

		cannon_balls[index]->apply_impulse(direction);
	}

	void Cannon_Controller::handle(const Message& message)
	{
		if (message.id == std::to_string(EventType::MOUSEBUTTONDOWN))
		{
			switch (message.get<int>(std::to_string(EventType::MOUSEBUTTONDOWN)))
			{
				case MouseButton::BUTTON_LEFT:
				{
					shoot = true;
					break;
				}
			}
		}
	}
}