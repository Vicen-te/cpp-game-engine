
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#pragma once

#include <Control_Component.hpp>
#include <Message_Listener.hpp>
#include <Message.hpp>
#include <queue>
#include <deque>
#include <functional>

using namespace Engine;

namespace Game
{

	using Hide_Shared_Entity = std::function<void(std::shared_ptr<Entity>)>;
	using Hide_Entity = std::function<void(Entity*)>;

	class Finish_Controller : public Control_Component
	{
	private:
		Hide_Shared_Entity hide_shared_entity;
		Hide_Entity hide_entity;
		std::vector< std::shared_ptr<Entity> > walls;
		bool finish = false;

	public:
		static int number;

	private:
		void check_finish();

	public:
		void start(std::vector< std::shared_ptr<Entity> > given_walls, Hide_Entity given_hide_entity, Hide_Shared_Entity given_hide_shared_entity)
		{
			walls = given_walls;
			hide_entity = given_hide_entity;
			hide_shared_entity = given_hide_shared_entity;
		}

		// void update(float deltaTime) override;
		void on_trigger(Collider* other_collider) override;
	};

}