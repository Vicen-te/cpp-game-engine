
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Collider.hpp"


namespace Engine
{

	namespace Components
	{

		class Cube_Collider : public Collider
		{

			std::vector<Vector3f> points;

		private:

			std::vector<Vector3f> create_points() const;

		public:

			Cube_Collider();

			~Cube_Collider() = default;

			std::vector<Vector3f> get_points() override;

			// AABB Collision Detection
			bool aabb_intersect_aabb(Cube_Collider* other_collider);
			void aabb_penetration_vector(Cube_Collider* other_collider);

			// Special for cubes
			bool check_cube_collsion(Cube_Collider* other_collider);
		};

	}

}