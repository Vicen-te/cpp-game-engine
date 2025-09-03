
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include "../headers/Cube_Collider.hpp"

#include "../headers/Entity.hpp"
#include "../headers/Transform_Component.hpp"

#include "glm/glm.hpp"
#include "glm/vec3.hpp"

#include <vector>

using namespace Engine::Math;

namespace Engine
{

	namespace Components
	{

		std::vector<Vector3f> Cube_Collider::create_points() const
		{
			std::vector<Vector3f> points(8, Vector3f(0));
			const int half = 4;

			points[0].z -= dimension.z;
			points[0].x -= dimension.x;

			points[1].z += dimension.z;
			points[1].x -= dimension.x;

			points[2].z += dimension.z;
			points[2].x += dimension.x;

			points[3].z -= dimension.z;
			points[3].x += dimension.x;

			for (int i = 0; i < half; ++i)
			{
				points[i + half] = points[i];
			}

			for (auto point = points.begin(); point != points.end() - half; ++point)
			{
				point->y -= dimension.y;
			}
			for (auto point = points.begin() + half; point != points.end(); ++point)
			{
				point->y += dimension.y;
			}

			return points;
		}

		Cube_Collider::Cube_Collider()
		{
			points = create_points();
		}

		std::vector<Vector3f> Cube_Collider::get_points()
		{
			std::vector<Vector3f> position_points;
			Vector3f& position = owner->get_component<Transform_Component>()->position;

			for (auto& point : points)
			{
				Vector3f new_pos = Vector3f(point.x + position.x, point.y + position.y, point.x + position.x);
				position_points.push_back(new_pos);
			}

			return position_points;
		}

		bool Cube_Collider::check_cube_collsion(Cube_Collider* other_collider)
		{
			const Vector3f& position = owner->get_component<Transform_Component>()->position;
			const Vector3f& other_position = other_collider->owner->get_component<Transform_Component>()->position;
			const Vector3f& other_half_dimension = other_collider->half_dimension;

			// Verificar colisión en el eje X
			bool collisionX = std::abs(position.x - other_position.x) < (half_dimension.x + other_half_dimension.x);

			// Verificar colisión en el eje Z
			bool collisionZ = std::abs(position.z - other_position.z) < (half_dimension.z + other_half_dimension.z);

			// Verificar si hay colisión en los tres ejes
			return collisionX && collisionZ;
		}

		bool Cube_Collider::aabb_intersect_aabb(Cube_Collider* other_collider)
		{
			Vector3f& position = owner->get_component<Transform_Component>()->position;
			Vector3f& other_position = other_collider->owner->get_component<Transform_Component>()->position;
			Vector3f& other_half_dimension = other_collider->half_dimension;

			// aabb_minkowski_difference
			Vector3f position_diff = Vector3f(position.x - other_position.x, position.y - other_position.y, position.z - other_position.z);
			Vector3f half_dimension_diff = Vector3f(half_dimension.x + other_half_dimension.x, half_dimension.y + other_half_dimension.y, half_dimension.z + other_half_dimension.z);

			// abb_min_max
			Vector3f min, max;
			min = Vector3f(position_diff.x - half_dimension_diff.x, position_diff.y - half_dimension_diff.y, position_diff.z - half_dimension_diff.z);
			max = Vector3f(position_diff.x + half_dimension_diff.x, position_diff.y + half_dimension_diff.y, position_diff.z + half_dimension_diff.z);

			// x && z
			return (min[0] <= 0 && max[0] >= 0 && min[2] <= 0 && max[2] >= 0);
		}

		void Cube_Collider::aabb_penetration_vector(Cube_Collider* other_collider)
		{
			Vector3f& position = owner->get_component<Transform_Component>()->position;
			Vector3f& other_position = other_collider->owner->get_component<Transform_Component>()->position;
			Vector3f& other_half_dimension = other_collider->half_dimension;

			// aabb_minkowski_difference
			Vector3f position_diff = Vector3f(position.x - other_position.x, position.y - other_position.y, position.z - other_position.z);
			Vector3f half_dimension_diff = Vector3f(half_dimension.x + other_half_dimension.x, half_dimension.y + other_half_dimension.y, half_dimension.z + other_half_dimension.z);

			// abb_min_max
			Vector3f min, max;
			min = Vector3f(position_diff.x - half_dimension_diff.x, position_diff.y - half_dimension_diff.y, position_diff.z - half_dimension_diff.z);
			max = Vector3f(position_diff.x + half_dimension_diff.x, position_diff.y + half_dimension_diff.y, position_diff.z + half_dimension_diff.z);

			Vector3f direction;

			float min_dist = std::abs(min.x);
			direction.x = min.x;
			direction.z = 0;

			if (std::abs(max.x) < min_dist)
			{
				min_dist = std::abs(max.x);
				direction.x = max.x;
			}

			if (std::abs(min.z) < min_dist)
			{
				min_dist = std::abs(min.z);
				direction.x = 0;
				direction.z = min.z;
			}

			if (std::abs(max.z) < min_dist)
			{
				direction.x = 0;
				direction.z = max.z;
			}

			position.x -= direction.x;
			position.z -= direction.z;
		}

	}

}