
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Body_2D_Shape.hpp"

namespace Engine
{
	namespace Components
	{

		struct Edge_2D_Shape : Body_2D_Shape
		{
			Vector2f vertex0, vertex1, vertex2, vertex3;

			/// Uses vertex0 and vertex3 to create smooth collision.
			bool oneSided;

			Edge_2D_Shape()
			{
				type = edge;
				vertex0.x = 0.0f;
				vertex0.y = 0.0f;
				vertex3.x = 0.0f;
				vertex3.y = 0.0f;
				oneSided = false;
			}

			/// Set this as a part of a sequence. 
			/// Vertex v0 precedes the edge and vertex v3 follows. 
			/// These extra vertices are used to provide smooth movement across junctions. 
			/// This also makes the collision one-sided. 
			/// The edge normal points to the right looking from v1 to v2.
			void SetOneSided(const Vector2f& v0, const Vector2f& v1, const Vector2f& v2, const Vector2f& v3)
			{
				vertex0 = v0;
				vertex1 = v1;
				vertex2 = v2;
				vertex3 = v3;
				oneSided = true;
			}

			/// Set this as an isolated edge. Collision is two-sided.
			void SetTwoSided(const Vector2f& v1, const Vector2f& v2)
			{
				vertex1 = v1;
				vertex2 = v2;
			}

		};

	}

}
