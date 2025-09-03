
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Node.hpp"
#include "Transform_Component.hpp"
#include <memory>

namespace Engine
{
	using namespace Components;
	using namespace Math;

	namespace Particles
	{

		struct Particle : Component
		{

			enum State
			{
				Disable, Enable
			};

			State state;
			State update;

			std::shared_ptr<Transform_Component> transform_component;
			float lifespan;

		public:

			Particle(std::shared_ptr<Transform_Component> given_transform_component) 
			:	
				transform_component(given_transform_component),
				state(State::Disable),
				update(State::Disable),
				lifespan(1)
			{}

			~Particle() = default;
		};

		using Particle_State = Particle::State;
		using Particle_Update = Particle::State;

	}

}
