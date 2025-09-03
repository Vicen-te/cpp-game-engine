
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>

#include <Rigid_Body_2D_Component.hpp>
#include <Emitter.hpp>

using namespace Engine::Scripts;
using namespace Engine::Components;
using namespace Engine::Particles;

namespace Game
{

	class Finish_2D_Scene : public Control_Component
	{

		std::vector<std::shared_ptr<Emitter>>  emitters;
		bool once;

	public:
		void start(std::vector<std::shared_ptr<Emitter>> given_emitters)
		{
			emitters = given_emitters;
		}

		void on_trigger_enter_2d(Body_2D* other_body) override;
	};

}
