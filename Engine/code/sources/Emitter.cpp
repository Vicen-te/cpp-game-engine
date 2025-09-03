
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include "../headers/Emitter.hpp"
#include "../headers/Entity.hpp"
#include "../headers/Scene.hpp"
#include <random>

namespace Engine::Particles
{
	Emitter::Emitter(Scene* scene, Particle_Properties& given_properties, Emitter_Update given_emitter_update)
	{
		emitter_update = given_emitter_update;
		properties = given_properties;
		particles.reserve(given_properties.size);

		static std::random_device rd;  // Seed
		static std::mt19937 gen(rd()); // Mersenne Twister generator
		std::uniform_real_distribution<> dis(0.f, 1.f);

		for (int i = 0; i < given_properties.size; ++i)
		{
			std::shared_ptr<Entity> particle = std::make_shared<Entity>("particle" + std::to_string(i));
			std::shared_ptr<Transform_Component> particle_transform = particle->add_component<Transform_Component>("transform");

			std::shared_ptr<Model_Component> particle_model = particle->add_component<Model_Component>("model", "../../../assets/2/standar/circle.obj");
			particles_model.push_back(particle_model);
			particle_model->set_material_color(Vector3f(dis(gen), dis(gen), dis(gen)));

			std::shared_ptr<Particle> particle_controller = particle->add_component<Particle>("particle_controller");
			particles_controller.push_back(particle_controller);

			particles.push_back(particle);
			scene->add_entity(particle);
		}
	}

	Emitter::~Emitter()
	{

	}

	void Emitter::play()
	{
		for (auto& particle : particles_controller)
		{
			particle->update = Particle_Update::Enable;
		}
	}

	void Emitter::stop()
	{
		for (auto& particle : particles_controller)
		{
			particle->update = Particle_Update::Disable;
		}
	}

	void Emitter::start()
	{
		for (auto& particle_model : particles_model)
		{
			particle_model.get()->visible = true;
		}

		for (auto& particle : particles_controller)
		{
			particle->state = Particle_State::Enable;

		}
	}

	void Emitter::finish()
	{
		for (auto& particle_model : particles_model)
		{
			particle_model.get()->visible = false;
		}

		for (auto& particle : particles_controller)
		{
			particle->state = Particle_State::Disable;
		}
	}

	void Emitter::update(float deltaTime)
	{
		for (int i = 0; i < particles.size(); ++i)
		{
			particles_model[i]->visible = particles_controller[i]->state;
		}

	}

}