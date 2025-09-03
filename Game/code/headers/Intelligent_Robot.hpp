
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <memory>
#include <queue>
#include <deque>

#include <cstdlib>
#include <ctime>
#include <maths.hpp>

#include <Control_Component.hpp>
#include <Message_Listener.hpp>
#include <Message.hpp>

using namespace Engine;
//using namespace Engine::Components;
//using namespace Engine::Math;


namespace Game
{

	class Intelligent_Robot : public Control_Component
	{
	private:
		std::queue< std::shared_ptr<Entity> > numbers;
		std::shared_ptr<Entity> actual_number;
		Vector2f direction;
		float min_distance = 1.75f;
		float velocity = 0.2f;
		bool finish = false;

		int number = 1;

	private:
		void get_next_number();
		void set_direction();
		void update_position(float deltaTime);

	public:

		void start(std::vector< std::shared_ptr<Entity> > given_numbers)
		{
			numbers = std::queue< std::shared_ptr<Entity> >(std::deque< std::shared_ptr<Entity> >(given_numbers.begin(), given_numbers.end()));
			get_next_number();
			set_direction();
		}

		void update(float deltaTime) override;
		void on_trigger(Collider* other_collider) override;
	};

}
