
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Finish_2D_Scene.hpp"

namespace Game
{
	void Finish_2D_Scene::on_trigger_enter_2d(Body_2D* other_body)
	{
		std::string body_name = other_body->get_owner_id();
		std::string sub_name = body_name.substr(0, 4);

		bool ball = sub_name == "ball";

		if (once || !ball) return;
		once = true;

		for (auto& emitter : emitters)
		{
			emitter->play();
		}
	}
}
