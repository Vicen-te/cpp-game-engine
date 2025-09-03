
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once 

#include <list>
#include <memory>

#include "Task.hpp"
#include "Collider.hpp"
#include "Cube_Collider.hpp"
#include "Control_Component.hpp"


namespace Engine
{

	using namespace Components;
	using namespace Scripts;
	using namespace Tasks;

	class Collider_Task : public Task
	{

		std::list< std::shared_ptr< Cube_Collider > > cube_colliders;
		std::list< std::shared_ptr< Control_Component > > controllers;

	public:
		Collider_Task(unsigned given_priority) : Task(given_priority) { }

		template <typename T>
		inline void add_collider(std::shared_ptr<T> collider) { }

		template <>
		inline void add_collider(std::shared_ptr<Cube_Collider> cube_collider)
		{
			cube_colliders.push_back(cube_collider);
		}

		template <typename T>
		inline void add_controller(std::shared_ptr < T > derived_control_component)
		{
			std::shared_ptr< Control_Component > control_component = std::dynamic_pointer_cast<Control_Component>(derived_control_component);
			// || std::find(controllers.begin(), controllers.end(), control_component) == controllers.end()) return;
			if (control_component != nullptr) controllers.push_back(control_component);
		}

		void execute(float deltaTime) override;
		void on_collision(Collider* collider, Collider* other_collider);
		void on_trigger(Collider* collider, Collider* other_collider);
	};

}
