
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "maths.hpp"
#include <memory>


namespace Engine
{
	using namespace Math;

	namespace Components
	{
		struct Body_3D_Shape
		{

		public:

			enum Type
			{
				none = -1,
				sphere = 0,
				box = 2,
			};

		protected:

			Type type;

		public:

			float mass;
			Vector3f localInertia;
			
			
			Body_3D_Shape() : 
				type(none), 
				mass(1), 
				localInertia(Vector3f(0)) 
			{}

			virtual ~Body_3D_Shape() = default;

			inline Type get_type() const { return type; }
		};
	}

}
