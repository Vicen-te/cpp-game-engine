
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <vector>
#include <list>
#include "maths.hpp"
#include "Particle.hpp"
#include "Emitter.hpp"
#include "Particle_Properties.hpp"

namespace Engine
{

	using namespace Math;

	namespace Particles
	{

		// particle task
		class Particle_Pool
		{
			Emitter_Update& emitter_update;
			Particle_Properties& properties;
			std::vector<std::shared_ptr<Particle>>& particles;
			std::list<std::shared_ptr<Particle>> active_particles;
			std::list<std::shared_ptr<Particle>> inactive_particles;

			float frecuency;

		public:

			Particle_Pool
			(
				std::vector<std::shared_ptr<Particle>>& given_particles,
				Particle_Properties& given_properties,
				Emitter_Update& given_emitter_update
			)
			:
				particles(given_particles),
				properties(given_properties),
				emitter_update(given_emitter_update),
				frecuency(0)
			{

				for (auto& particle : particles)
				{
					inactive_particles.push_back(particle);
				}
			}

			void update(float deltaTime)
			{
				update_particles(deltaTime);
				if(can_reactivate(deltaTime)) reactivate();
			}

			void update_particles(float deltaTime)
			{
				std::list<std::shared_ptr<Particle>> remove_particles;

				for (auto& particle : active_particles)
				{
					if (particle->update == Particle_Update::Disable) return;
					emitter_update(particle, deltaTime);
					if (is_disable(particle))
					{
						particle->state = Particle_State::Disable;
						inactive_particles.push_back(particle);
						remove_particles.push_back(particle);
					}
				}

				for (auto& particle : remove_particles)
				{
					active_particles.remove(particle);
				}
			}

			bool is_disable(std::shared_ptr<Particle> particle)
			{
				return particle->lifespan <= 0 || particle->state == Particle_State::Disable;
			}

			bool can_reactivate(float deltaTime)
			{
				frecuency += deltaTime;
				return frecuency >= properties.spawn_frecuency;
			}

			void reactivate()
			{
				frecuency = 0;
				if (inactive_particles.size() == 0) return;

				auto particle = inactive_particles.front();
				active_particles.push_back(particle);
				inactive_particles.pop_front();

				particle->state = Particle_State::Enable;
				particle->lifespan = properties.lifespan;

				particle->transform_component->position = properties.start_position;
				particle->transform_component->rotation = properties.start_rotation;
				particle->transform_component->scale = properties.start_scale;
			}

		};

	}

}
