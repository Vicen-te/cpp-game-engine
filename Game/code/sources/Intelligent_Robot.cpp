
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Intelligent_Robot.hpp"

#include "../headers/Number_Controller.hpp"

#include <maths.hpp>
#include <memory>
#include <string>

#include <Event.hpp>
#include <Entity.hpp>
#include <Transform_Component.hpp>
#include <Cube_Collider.hpp>



namespace Game
{

	void Intelligent_Robot::get_next_number()
	{
		if (numbers.empty())
		{
			finish = true;
			return;
		}
		actual_number = numbers.front();
		numbers.pop();
	}

	void Intelligent_Robot::set_direction()
	{
		direction.x = actual_number->get_component<Transform_Component>()->position.x - owner->get_component<Transform_Component>()->position.x;
		direction.y = actual_number->get_component<Transform_Component>()->position.z - owner->get_component<Transform_Component>()->position.z;
		glm::normalize(direction);
	}

	void Intelligent_Robot::update_position(float deltaTime)
	{
		owner->get_component<Transform_Component>()->position.x += velocity * direction.x * deltaTime;
		owner->get_component<Transform_Component>()->position.z += velocity * direction.y * deltaTime;
	}

	void Intelligent_Robot::update(float deltaTime)
	{
		if (finish) return;
		update_position(deltaTime);
	}

	void Intelligent_Robot::on_trigger(Collider* other_collider)
	{
		if (other_collider->owner->get_id() == "Number" + std::to_string(number))
		{
			get_next_number();
			set_direction();
			++number;
		}
	}
}