
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Body_2D_Shape.hpp"
#include <vector>

namespace Engine
{
	namespace Components
	{

		struct Polygon_2D_Shape : Body_2D_Shape
		{
			/// <summary>
			/// 8 vertex Max
			/// </summary>
			std::vector<Vector2f> points;
			Vector2f center;


			Polygon_2D_Shape()
			{
				type = polygon;
				center = Vector2f(0);
			}

		};

	}

}
