
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
// C++
#include <memory>
#include <vector>
#include <map>

// Custom
#include "Task.hpp"
#include "Component.hpp"
#include "Emitter.hpp"
#include "Particle_Pool.hpp"

namespace Engine
{
	using namespace Components;
	using namespace Particles;

	namespace Tasks
	{

		class Particle_Task : public Task
		{
		private:
			std::map<std::shared_ptr<Emitter>, std::shared_ptr<Particle_Pool>> map;

		public:

			Particle_Task(unsigned given_priority) : Task(given_priority) {}

			template <typename T>
			inline void add_component(std::shared_ptr<T> emitter) { }

			template <>
			inline void add_component(std::shared_ptr<Emitter> emitter)
			{
				std::shared_ptr<Particle_Pool> particle_pool = std::make_shared<Particle_Pool>
					(
						emitter->get_particles(), 
						emitter->get_properties(), 
						emitter->get_emitter_update()
					);

				map[emitter] = particle_pool;
			}

			void execute(float deltaTime) override;
		};
	}
}
