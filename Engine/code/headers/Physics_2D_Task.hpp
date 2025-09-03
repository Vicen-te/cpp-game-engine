
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
// C++
#include <memory>
#include <vector>
#include <map>

// Custom
#include "Task.hpp"
#include "Rigid_Body_2D_Component.hpp"
#include "Revolute_Joint_2D_Component.hpp"
#include "Contact_Listener_2D.hpp"


class b2World;
//struct b2BodyDef;
 
namespace Engine
{
	using namespace Components;

	namespace Tasks
	{
		using World = b2World;

		class Physics_2D_Task : public Task
		{
			std::shared_ptr<World> physics_world;
			std::unique_ptr<Contact_Listener_2D> contact_listener;

			std::vector<std::shared_ptr<Rigid_Body_2D_Component>> rigid_bodies;
			std::vector<std::shared_ptr<Revolute_Joint_2D_Component>> revolute_joints;

		private:

			void create_rigid_body(std::shared_ptr<Rigid_Body_2D_Component> rigid_body);
			void create_revolute_joint(std::shared_ptr<Revolute_Joint_2D_Component> revolute_joint);

		public:

			Physics_2D_Task(unsigned given_priority);
			~Physics_2D_Task();

			template <typename T>
			inline void create_component(std::shared_ptr<T> physics) { }

			template <>
			inline void create_component(std::shared_ptr<Rigid_Body_2D_Component> rigid_body)
			{
				create_rigid_body(rigid_body);
			}

			template <>
			inline void create_component(std::shared_ptr<Revolute_Joint_2D_Component> revolute_joint)
			{
				create_revolute_joint(revolute_joint);
			}

			void execute(float deltaTime) override;

		};
	}
}
