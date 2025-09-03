
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include "../headers/Collider_Task.hpp"

#include "../headers/Entity.hpp"


namespace Engine
{

	void Collider_Task::execute(float deltaTime)
	{
		for (auto& cube_collider : cube_colliders)
		{
			for (auto& other_cube_collider : cube_colliders)
			{
				//printf("Cube: %f, %f, %f - Other: %f, %f, %f\n", position.x, position.y, position.z, other_position.x, other_position.y, other_position.z);
				if (!cube_collider->enable || !other_cube_collider->enable) continue;
				else if (cube_collider == other_cube_collider) continue;
				else if (cube_collider->aabb_intersect_aabb(other_cube_collider.get()))
				{
					if (cube_collider->trigger || other_cube_collider->trigger)
					{
						//std::cout << "trigger" << std::endl;
						on_trigger(cube_collider.get(), other_cube_collider.get());
					}
					else if (!cube_collider->static_object && other_cube_collider->static_object)
					{
						//std::cout << "static" << std::endl;
						cube_collider->aabb_penetration_vector(other_cube_collider.get());
						on_collision(cube_collider.get(), other_cube_collider.get());
					}
					else if (!cube_collider->static_object && !other_cube_collider->static_object)
					{
						//std::cout << "non static" << std::endl;
					}
				}
			}
		}
	}

	void Collider_Task::on_collision(Collider* collider, Collider* other_collider)
	{
		// utiliza control component, bruh!
		for (auto& controller : controllers)
		{
			Collider* controller_owner_collider = controller->owner->get_component<Collider>().get();
			if (controller_owner_collider == collider)
				controller->on_collision(other_collider);
		}
	}

	void Collider_Task::on_trigger(Collider* collider, Collider* other_collider)
	{
		for (auto& controller : controllers)
		{
			Collider* controller_owner_collider = controller->owner->get_component<Collider>().get();
			if (controller_owner_collider == collider)
				controller->on_trigger(other_collider);
		}
	}

}

