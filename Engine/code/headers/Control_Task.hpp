
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once 

#include <list>
#include <memory>

#include "Task.hpp"
#include "Control_Component.hpp"


namespace Engine
{
	using namespace Tasks;
	using namespace Components;

	namespace Scripts
	{

		class Control_Task : public Task
		{

			std::list<std::shared_ptr<Control_Component>> controllers;

		public:

			Control_Task(unsigned given_priority) : Task(given_priority) { }
			~Control_Task() = default;

			template <typename T>
			void add_controller(std::shared_ptr<T> derived_control_component)
			{
				std::shared_ptr<Control_Component> control_component = std::dynamic_pointer_cast<Control_Component>(derived_control_component);
				if (control_component != nullptr) controllers.push_back(control_component);
			}

			void execute(float deltaTime) override
			{
				for (auto& controller : controllers)
				{
					controller->update(deltaTime); //< se va actualizar aquella que tenga el componente de controller
				}
			}

		};

	}

}
