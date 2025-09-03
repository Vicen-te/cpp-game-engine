
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Robot_Controller.hpp"

#include "../headers/Finish_Controller.hpp"

#include <maths.hpp>

#include <Collider.hpp>
#include <Entity.hpp>
#include <Transform_Component.hpp>



namespace Game
{

	void Robot_Controller::update_position(float deltaTime)
	{
		owner->get_component<Transform_Component>()->position.x += velocity * direction.x * deltaTime;
		owner->get_component<Transform_Component>()->position.z += velocity * direction.y * deltaTime;
	}

	void Robot_Controller::random_variance()
	{
		variance = min + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (max - min)));
	}

	void Robot_Controller::update(float deltaTime)
	{
		if (Finish_Controller::number > 5) return;
		update_position(deltaTime);
	}

	void Robot_Controller::on_collision(Collider* other_collider)
	{
		// sound
		warning_sound->play(-1, 0);

		std::string name = other_collider->owner->get_id();
		name.pop_back();
		if (name != "Wall") return;

		glm::vec3& other_position = other_collider->owner->get_component<Transform_Component>()->position;

		random_variance();

		// Center point (0,0,0)
		// 0 = x vertical walls
		if (other_position.x < 0 || other_position.x > 0)  direction.x *= -(1 + variance);
		// 0 = z horizontal walls
		if (other_position.z < 0 || other_position.z > 0)  direction.y *= -(1 + variance);
	}

}