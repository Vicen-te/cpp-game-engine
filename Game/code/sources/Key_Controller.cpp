
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Key_Controller.hpp"

#include <maths.hpp>
#include <Entity.hpp>

using namespace Engine::Events;
using namespace Engine::Math;

namespace Game
{
	void Key_Controller::move()
	{
		float pi = (float)Engine::Math::pi;
		hinge_constraint->set_limits_radians(-pi, pi);
		hinge_constraint->rotate(-2, -10);
	}

	void Key_Controller::hide()
	{
		model->visible = false;
	}

	void Key_Controller::update(float deltaTime)
	{
		
	}

	void Key_Controller::on_trigger_enter_3d(Rigid_Body_3D_Component* other_body)
	{
		std::string name_to_compare = "tank";
		std::string body_name = other_body->owner->get_id();
		std::string sub_name = body_name.substr(0, name_to_compare.size());

		bool tank = sub_name == name_to_compare;

		if (tank)
		{
			hide();
			move();
		}
	}
}