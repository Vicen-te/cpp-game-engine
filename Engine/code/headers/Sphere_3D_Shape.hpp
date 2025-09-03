
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Body_3D_Shape.hpp"

namespace Engine
{
	using namespace Math;

	namespace Components
	{

		struct Sphere_3D_Shape : Body_3D_Shape
		{
			float radius;
			Sphere_3D_Shape(float given_scale = 1) : radius(given_scale)
			{
				type = Type::sphere;
			}
			virtual ~Sphere_3D_Shape() = default;
		};

	}

}
