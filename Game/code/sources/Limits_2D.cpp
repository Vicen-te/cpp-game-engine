
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Limits_2D.hpp"

namespace Game
{
	void Limits_2D::on_trigger_enter_2d(Body_2D* other_body)
	{
		std::string body_name = other_body->get_owner_id();
		std::string sub_name = body_name.substr(0, 3);
		bool car = sub_name == "car";

		if (!car) return;

		wheel1_rb->set_transform(wheel1_start_position, 0);
		wheel2_rb->set_transform(wheel2_start_position, 0);
		basket_rb->set_transform(basket_start_position, 0);
		car_rb->set_transform(car_start_position, 0);
	}
}
