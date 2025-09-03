
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Finish_Controller.hpp"

#include <string>
#include <Entity.hpp>



namespace Game
{

	int Finish_Controller::number = 1;

	void Finish_Controller::check_finish()
	{
		if (number != 5) return;
		for (auto& wall : walls)
		{
			hide_shared_entity(wall);
		}
	}

	void Finish_Controller::on_trigger(Collider* other_collider)
	{
		if (other_collider->owner->get_id() == "Number" + std::to_string(number))
		{
			check_finish();
			hide_entity(other_collider->owner);
			++number;
		}
	}

}

