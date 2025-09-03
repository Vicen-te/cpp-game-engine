
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Particle_Task.hpp"
#include "../headers/Entity.hpp"


namespace Engine::Tasks
{
	void Particle_Task::execute(float deltaTime)
	{
		for (auto& item : map)
		{
			item.second->update(deltaTime);
			item.first->update(deltaTime);
		}
	}
}


