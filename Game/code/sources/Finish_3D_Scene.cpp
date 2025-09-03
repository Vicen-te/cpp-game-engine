
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Finish_3D_Scene.hpp"
#include <Entity.hpp>

namespace Game
{
	void Finish_3D_Scene::reproduce_particles()
	{
		for (auto& emitter : emitters)
		{
			emitter->play();
		}
	}

	void Finish_3D_Scene::update(float deltaTime)
	{
		bool collision = true;
		for (auto& block : blocks)
		{
			collision &= block->has_collide();
		}

		if (collision) reproduce_particles();
	}
}