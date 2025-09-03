
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Body_2D_Shape.hpp"

namespace Engine
{
	namespace Components
	{

		struct Box_2D_Shape : Body_2D_Shape
		{
			float width, height;
			Vector2f center;
			float angle;

			Box_2D_Shape()
			{
				type = box;
				width = 1.f;
				height = 1.f;
				center = Vector2f(0);
				angle = 0.f;
			}

			void set_degrees(float given_angle)
			{
				angle = given_angle * (float)(pi / 180);
			}

		};

	}

}
