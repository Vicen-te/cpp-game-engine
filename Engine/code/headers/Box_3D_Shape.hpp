
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Body_3D_Shape.hpp"

// Forward declaration

namespace Engine
{
	namespace Components
	{
		struct Box_3D_Shape : Body_3D_Shape
		{
			Vector3f dimension;
			Box_3D_Shape(Vector3f given_dimension = Vector3f(1)): dimension(given_dimension)
			{
				type = Type::box;
			}
			virtual ~Box_3D_Shape() = default;
		};

	}

}
