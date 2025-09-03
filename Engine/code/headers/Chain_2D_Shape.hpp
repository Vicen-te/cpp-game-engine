
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Body_2D_Shape.hpp"
#include <vector>

namespace Engine
{
	namespace Components
	{

		struct Chain_2D_Shape : Body_2D_Shape
		{
			/// The edge normal depends on the winding order. 
			/// counter-clockwise winding order orients the normal outwards and a clockwise winding order orients the normal inwards.
			std::vector<Vector2f> points;
			Vector2f center;

			Chain_2D_Shape()
			{
				type = chain;
				center = Vector2f(0);
			}

		};

	}

}
