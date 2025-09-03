
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>
#include <Emitter.hpp>

#include "Block_Controller.hpp"
#include <vector>
#include <memory>

using namespace Engine::Components;
using namespace Engine::Particles;

namespace Game
{

	class Finish_3D_Scene : public Control_Component
	{

		std::vector<std::shared_ptr<Block_Controller>> blocks;
		std::vector<std::shared_ptr<Emitter>> emitters;

	private:
		void reproduce_particles();

	public:

		void start
		(
			std::vector<std::shared_ptr< Block_Controller>> given_blocks,
			std::vector<std::shared_ptr<Emitter>> given_emitters
		)
		{
			blocks = given_blocks;
			emitters = given_emitters;
		}

		void update(float deltaTime) override;
	};

}
