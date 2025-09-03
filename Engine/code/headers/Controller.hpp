
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Collider.hpp"
#include "Body_2D.hpp"
#include "Rigid_Body_3D_Component.hpp"

namespace Engine
{

	using namespace Components;

	namespace Scripts
	{

		struct Controller
		{
			virtual void update(float deltaTime) {}
			virtual void on_collision(Collider* other_collider) {}
			virtual void on_trigger(Collider* other_collider) {}


			virtual void on_trigger_enter_2d(Body_2D* other_body) {}
			virtual void on_trigger_exit_2d(Body_2D* other_body) {}

			virtual void on_collision_enter_2d(Body_2D* other_body) {}
			virtual void on_collision_exit_2d(Body_2D* other_body) {}


			virtual void on_trigger_enter_3d(Rigid_Body_3D_Component* other_body) {}
			virtual void on_trigger_exit_3d(Rigid_Body_3D_Component* other_body) {}

			virtual void on_collision_enter_3d(Rigid_Body_3D_Component* other_body) {}
			virtual void on_collision_exit_3d(Rigid_Body_3D_Component* other_body) {}
		};

	}
	
}
