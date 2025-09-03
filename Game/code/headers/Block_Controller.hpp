
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>

using namespace Engine::Components;
using namespace Engine::Math;

namespace Game
{

	class Block_Controller : public Control_Component
	{
		bool collision = false;

	public:

		bool has_collide() const;
		void on_collision_enter_3d(Rigid_Body_3D_Component* other_body) override;
	};

}
