
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
// C++
#include <memory>
#include <map>

// Custom
#include "Task.hpp"
#include "Light_Component.hpp"
#include "Model_Component.hpp"
#include "Camera_Component.hpp"


// Forward Declaration
namespace glt
{
	class Render_Node;
}

namespace Engine
{

	using namespace Components;

	// Forward Declaration
	class Window;

	namespace Tasks
	{

		class Render_Task : public Task
		{
			Window* window;

			std::unique_ptr< glt::Render_Node > renderer;

			std::map < std::string, std::shared_ptr< Light_Component > > light_components;
			std::map < std::string, std::shared_ptr< Model_Component > > model_components;
			std::map < std::string, bool > model_visiblity_components;
			std::map < std::string, std::shared_ptr< Camera_Component > > camera_components;

		private:

			void create_light_component(std::shared_ptr<Light_Component> light_component);
			void create_camera_component(std::shared_ptr<Camera_Component> camera_component);
			void create_model_component(std::shared_ptr<Model_Component> model_component);
			void hide_model_component(std::shared_ptr<Model_Component> given_model_component);
			void set_visible_model_component(std::shared_ptr<Model_Component> given_model_component, bool visible);
			// void delete_model_component(std::shared_ptr<Model_Component> model_component);

		public:

			Render_Task(Window* given_window, unsigned given_priority);
			~Render_Task();


			template<typename T>
			inline void create_component(std::shared_ptr<T> component) {  }


			template<typename T>
			inline void hide_component(std::shared_ptr< T > component) {}

			//template<typename T>
			//inline void delete_component(std::shared_ptr< T > component) {}

			void execute(float deltaTime) override;
		};

		// Specific Types
		template< >
		inline void Render_Task::create_component(std::shared_ptr<Light_Component> light_component)
		{
			create_light_component(light_component);
		}

		template< >
		inline void Render_Task::create_component(std::shared_ptr<Camera_Component> camera_component)
		{
			create_camera_component(camera_component);
		}

		template< >
		inline void Render_Task::create_component(std::shared_ptr<Model_Component> model_component)
		{
			create_model_component(model_component);
		}

		template<>
		inline void Render_Task::hide_component(std::shared_ptr<Model_Component> model_component)
		{
			hide_model_component(model_component);
		}
	}

}


// Se podría crear un modelo polygonal y que este sea una convinación de triángulos¿?