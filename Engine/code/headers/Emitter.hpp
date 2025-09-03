
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <vector>
#include <memory>
#include "Particle.hpp"
#include "Particle_Properties.hpp"
#include "Model_Component.hpp"
#include <functional>

namespace Engine
{
	using namespace Components;

	class Scene;
	class Entity;

	namespace Particles
	{
		using Emitter_Update = std::function<void(std::shared_ptr<Particle> particle, float deltaTime)>;

		// particle task
		class Emitter : public Component
		{
			Emitter_Update emitter_update;
			std::vector<std::shared_ptr<Entity>> particles;
			std::vector<std::shared_ptr<Particle>> particles_controller;
			std::vector<std::shared_ptr<Model_Component>> particles_model;
			Particle_Properties properties;

		public:

			Emitter(Scene* scene, Particle_Properties& given_properties, Emitter_Update given_emitter_update);
			~Emitter();

			void set_particles(std::vector<std::shared_ptr<Particle>>& given_particles) { particles_controller = given_particles; }
			std::vector<std::shared_ptr<Particle>>& get_particles() { return particles_controller; }
			Particle_Properties& get_properties() { return properties; }
			Emitter_Update& get_emitter_update() { return emitter_update; }

			void start();
			void stop();

			void play();
			void finish();

			void update(float deltaTime);
		};

	}

}
