
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <vector>
#include <Maths.hpp>
#include <Control_Component.hpp>
#include <Rigid_Body_2D_Component.hpp>
#include <Transform_Component.hpp>

using namespace Engine::Scripts;
using namespace Engine::Math;
using namespace Engine::Components;

namespace Game
{

	class Lift_Controller : public Control_Component
	{

		std::shared_ptr<Transform_Component> transform;
		std::shared_ptr<Rigid_Body_2D_Component> lift_rigid_body;
		std::vector<Vector3f> checkpoints;

		Vector2f velocity = Vector2f(0,5);
		int actual_checkpoint = -1;
		bool move = false;
		bool once = false;

	public:
		void start
		(
			std::shared_ptr<Rigid_Body_2D_Component> given_lift_rigid_body,
			Vector3f given_first_check_point,
			Vector3f given_second_check_point
		);

		int get_checkpoint() const
		{
			return actual_checkpoint;
		}

		void set_checkpoint(int number)
		{
			if (actual_checkpoint != number) move = true;
			actual_checkpoint = number;
		}

		void update(float deltaTime) override;
	};

}
