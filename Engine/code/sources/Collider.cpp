
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include "../headers/Collider.hpp"

#include "glm/glm.hpp"
#include "glm/vec3.hpp"

namespace Engine
{

	namespace Components
	{
	
		Collider::Collider() : dimension(Vector3f(1)), half_dimension(Vector3f(0.5f)) { }

		void Collider::set_halfdimension()
		{
			half_dimension.x = dimension.x / 2;
			half_dimension.y = dimension.y / 2;
			half_dimension.z = dimension.z / 2;
		}

	}

}