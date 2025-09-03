
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Block_Controller.hpp"
#include "../headers/Entity.hpp"

namespace Game
{
	bool Block_Controller::has_collide() const
	{
		return collision;
	}

	void Block_Controller::on_collision_enter_3d(Rigid_Body_3D_Component* other_body)
	{
		std::string name_to_compare = "cannon_ball";
		std::string body_name = other_body->owner->get_id();
		std::string sub_name = body_name.substr(0, name_to_compare.size());

		bool cannon_ball = sub_name == name_to_compare;

		if(cannon_ball) collision = true;
	}

}