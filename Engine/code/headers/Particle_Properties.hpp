
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <memory>
#include "maths.hpp"

namespace Engine
{

	using namespace Math;

	namespace Particles
	{
		struct Particle_Properties
		{
			Vector3f start_position = Vector3f(0);
			Vector3f start_rotation = Vector3f(0);
			Vector3f start_scale    = Vector3f(1);

			float    lifespan = 1;
			float	 spawn_frecuency = 0.1f;
			size_t   size = 5;
		};
	}

}
