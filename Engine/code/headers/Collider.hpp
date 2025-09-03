
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <vector>

#include "maths.hpp"
#include "Component.hpp"

namespace Engine
{
	using namespace Math;

	namespace Components
	{
		class Collider : public Component
		{

		protected:

			// Dimensions
			Vector3f dimension;
			Vector3f half_dimension;
			bool colliding = false;

		public:

			bool trigger = false;
			bool static_object = false;
			bool enable = true;

		private:

			void set_halfdimension();

		public:

			Collider();
			virtual ~Collider() = default;

			virtual std::vector<Vector3f> get_points() = 0;

			inline const bool has_collide() const 
			{ 
				return colliding; 
			}

			inline void set_dimension(Vector3f given_dimension)
			{
				dimension = given_dimension;
				set_halfdimension();
			}
		};

	}
}

