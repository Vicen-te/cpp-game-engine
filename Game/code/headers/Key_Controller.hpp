
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>

#include <Model_Component.hpp>
#include <Hinge_Constraint_3D_Component.hpp>

using namespace Engine::Components;

namespace Game
{

	class Key_Controller : public Control_Component
	{

		std::shared_ptr<Model_Component> model;
		std::shared_ptr<Hinge_Constraint_3D_Component> hinge_constraint;

	private:

		void move();
		void hide();

	public:

		void start
		(
			std::shared_ptr<Model_Component> given_model,
			std::shared_ptr<Hinge_Constraint_3D_Component> given_hinge_constraint
		)
		{
			model = given_model;
			hinge_constraint = given_hinge_constraint;
		}

		void update(float deltaTime) override;

		void on_trigger_enter_3d(Rigid_Body_3D_Component* other_body) override;
	};

}
