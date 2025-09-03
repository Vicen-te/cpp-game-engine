
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <string>

#include "Window.hpp"
#include "Kernel.hpp"

#include "Input_Task.hpp"
#include "Render_Task.hpp"
#include "Control_Task.hpp"
#include "Collider_Task.hpp"
#include "Physics_2D_Task.hpp"
#include "Physics_3D_Task.hpp"
#include "Particle_Task.hpp"

#include "Audio_Manager.hpp"
#include "Message_Dispatcher.hpp"

#include "Transform_Component.hpp"
#include "Music_Component.hpp"
#include "Sound_Component.hpp"

#include <type_traits>

namespace Engine
{
	using namespace Tasks;
	using namespace Audios;
	using namespace Components;
	using namespace Scripts;

	class Entity;

	class Scene
	{

		Kernel kernel;
		Window* window;

		Input_Task input_task;
		Render_Task render_task;
		Control_Task control_task;
		Collider_Task collider_task;
		Physics_2D_Task physics_2d_task;
		Physics_3D_Task physics_3d_task;
		Particle_Task particle_task;

		Audio_Manager audio_manager;
		Message_Dispatcher message_dispatcher;

		std::list<std::shared_ptr<Entity>> entities;

	public:

		static Scene* scene;

	public:

		Scene(Window* window);

		inline void run()
		{
			kernel.run();
		}

		inline void stop()
		{
			audio_manager.stop();
			kernel.stop();
		}

		inline Message_Dispatcher& get_message_dispatcher()
		{
			return message_dispatcher;
		}

		void hide_entity(Entity* entity, bool hide = false);

		inline void hide_entity(std::shared_ptr<Entity> entity, bool hide = false)
		{
			hide_entity(entity.get(), hide);
		}

		inline void add_entity(std::shared_ptr<Entity> entity)
		{
			entities.push_back(entity);
		}

		inline void remove_entity(std::shared_ptr<Entity> entity)
		{
			entities.remove(entity);
		}

	private:

		void update_physics_2d_transform(std::shared_ptr<Rigid_Body_2D_Component> rigid_body);
		void update_physics_3d_transform(std::shared_ptr<Rigid_Body_3D_Component> rigid_body);

		template<typename T>
		inline void create_2d_physics(std::shared_ptr<T> collider)
		{
			return physics_2d_task.create_component<T>(collider);
		}

		template<typename T>
		inline void add_3d_physics(std::shared_ptr<T> collider)
		{
			return physics_3d_task.create_component<T>(collider);
		}

		template<typename T>
		inline void add_emitter(std::shared_ptr<T> emitter)
		{
			return particle_task.add_component<T>(emitter);
		}

		template<typename T>
		inline void add_collider(std::shared_ptr<T> collider)
		{
			return collider_task.add_collider<T>(collider);
		}

		template<typename T>
		inline void add_audio(std::shared_ptr<T> audio)
		{
			audio_manager.add_audio<T>(audio);
		}

		template<typename T>
		inline void create_renderer(std::shared_ptr<T> render)
		{
			render_task.create_component<T>(render);
		}

		template<typename T>
		inline void add_controller(std::shared_ptr<T> controller)
		{
			control_task.add_controller<T>(controller);
			collider_task.add_controller(controller);
		}

		template<typename Base, typename Derived>
		inline bool instance_of(const Derived* ptr)
		{
			return dynamic_cast<const Base*>(ptr) != nullptr;
		}

	public:

		template<typename T>
		inline void add_component(std::shared_ptr<T> component)
		{
			if (instance_of<Control_Component>(component.get())) add_controller<T>(component);
		}

		template<typename T>
		inline void add_component(std::shared_ptr<T> other_component, std::shared_ptr<T> component)
		{
			if (instance_of<Control_Component>(component.get())) add_controller<T>(component);
		}

		template<>
		inline void add_component(std::shared_ptr<Emitter> emitter)
		{
			add_emitter<Emitter>(emitter);
		}

		template<>
		inline void add_component(std::shared_ptr<Rigid_Body_2D_Component> rigid_body)
		{
			create_2d_physics<Rigid_Body_2D_Component>(rigid_body);

			// Update start position
			update_physics_2d_transform(rigid_body);
		}

		template<>
		inline void add_component(std::shared_ptr<Rigid_Body_3D_Component> rigid_body)
		{
			add_3d_physics<Rigid_Body_3D_Component>(rigid_body);

			// Update start position
			update_physics_3d_transform(rigid_body);
		}

		template<>
		inline void add_component(std::shared_ptr<Vehicle_3D_Component> vehicle)
		{
			add_3d_physics<Vehicle_3D_Component>(vehicle);
		}

		template<>
		inline void add_component(std::shared_ptr<Slider_Constraint_3D_Component> slider_constarint)
		{
			add_3d_physics<Slider_Constraint_3D_Component>(slider_constarint);
		}

		template<>
		inline void add_component(std::shared_ptr<Generic_Constraint_3D_Component> generic_constraint)
		{
			add_3d_physics<Generic_Constraint_3D_Component>(generic_constraint);
		}

		template<>
		inline void add_component(std::shared_ptr<Hinge_Constraint_3D_Component> hinge_constraint)
		{
			add_3d_physics<Hinge_Constraint_3D_Component>(hinge_constraint);
		}

		template<>
		inline void add_component(std::shared_ptr<Trigger_3D_Component> trigger)
		{
			add_3d_physics<Trigger_3D_Component>(trigger);
		}

		template<>
		inline void add_component(std::shared_ptr<Revolute_Joint_2D_Component> revolute_joint)
		{
			create_2d_physics<Revolute_Joint_2D_Component>(revolute_joint);
		}

		template<>
		inline void add_component(std::shared_ptr<Cube_Collider> collider)
		{
			add_collider<Cube_Collider>(collider);
		}

		template<>
		inline void add_component(std::shared_ptr<Light_Component> light)
		{
			create_renderer<Light_Component>(light);
		}

		template<>
		inline void add_component(std::shared_ptr<Camera_Component> camera)
		{
			create_renderer<Camera_Component>(camera);
		}

		template<>
		inline void add_component(std::shared_ptr<Model_Component> model)
		{
			create_renderer<Model_Component>(model);
		}

		template<>
		inline void add_component(std::shared_ptr<Music_Component> music)
		{
			add_audio<Music_Component>(music);
		}

		template<>
		inline void add_component(std::shared_ptr<Sound_Component> sound)
		{
			add_audio<Sound_Component>(sound);
		}

	};

}
