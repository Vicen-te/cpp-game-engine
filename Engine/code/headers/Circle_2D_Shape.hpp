
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Body_2D_Shape.hpp"

namespace Engine
{
	namespace Components
	{

		struct Circle_2D_Shape : Body_2D_Shape
		{
			float radius;

			Circle_2D_Shape()
			{
				type = circle;
				radius = 0.0f;
			}

		};

	}

}
