
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

// Headers
#include "../headers/Render_Task.hpp"

// C++
#include <memory>

// OpenGLToolkit
#include <Node.hpp>
#include <Model.hpp>
#include <Model_Obj.hpp>
#include <Render_Node.hpp>
#include <Light.hpp>

// Custom
#include "../headers/Entity.hpp"
#include "../headers/Window.hpp"
#include "../headers/Light_Component.hpp"
#include "../headers/Model_Component.hpp"
#include "../headers/Camera_Component.hpp"
#include "../headers/math.hpp"
#include "../headers/Transform_Component.hpp"


namespace Engine
{
	namespace Tasks
	{

		Render_Task::Render_Task(Window* given_window, unsigned given_priority) : window(given_window), Task(given_priority)
		{
			renderer.reset(new glt::Render_Node);
		}

		Render_Task::~Render_Task()
		{
			// En este caso es necesario definir explícitamente el destructor en el archivo
			// de implementación (CPP) para que el compilador pueda destruir el Render_Node
			// pese a que no hay código explícito.
		}

		void Render_Task::create_light_component(std::shared_ptr<Light_Component> light_component)
		{
			// if (std::find(light_components.begin(), light_components.end(), light_component) == light_components.end()) return;

			auto light = std::make_shared< glt::Light >();
			std::string name = "Light" + std::to_string(light_components.size());
			renderer->add("Light" + light_components.size(), light);

			light_component->model = light;
			light_components[name] = light_component;
		}

		void Render_Task::create_camera_component(std::shared_ptr<Camera_Component> camera_component)
		{
			// if (std::find(camera_components.begin(), camera_components.end(), camera_component) == camera_components.end()) return;

			auto camera = std::make_shared< glt::Camera >(glt::Camera(0, 0, 0, 0));
			std::string name = "Camera" + std::to_string(camera_components.size());
			renderer->add(name, camera);

			camera_component->model = camera;
			camera_components[name] = camera_component;
		}

		void Render_Task::create_model_component(std::shared_ptr<Model_Component> model_component)
		{
			// if (std::find(model_components.begin(), model_components.end(), model_component) == model_components.end()) return;

			std::shared_ptr< glt::Model> model = std::make_shared< glt::Model >(glt::Model_Obj(model_component->path));
			/*	path != "\0"
				? std::make_shared< glt::Model >(glt::Model_Obj(path))
				: std::make_shared< glt::Model >(glt::Model());*/

			std::string name = "Model" + std::to_string(model_components.size());
			renderer->add(name, model);

			model_component->model = model;
			model_components[name] = model_component;
			model_visiblity_components[name] = true;
		}

		void Render_Task::hide_model_component(std::shared_ptr<Model_Component> given_model_component)
		{
			set_visible_model_component(given_model_component, false);
		}

		void Render_Task::set_visible_model_component(std::shared_ptr<Model_Component> given_model_component, bool visible)
		{
			for (auto& model_component : model_components)
			{
				if (model_component.second == given_model_component)
				{
					auto& model_component_id = model_component.first;
					glt::Node* node = renderer->get(model_component_id);

					node->set_visible(visible);
					model_visiblity_components[model_component_id] = visible;
				}
			}
		}

		void Render_Task::execute(float deltaTime)
		{
			// Se ajusta el viewport por si el tamaño de la ventana ha cambiado:
			GLsizei width = GLsizei(window->get_width());
			GLsizei height = GLsizei(window->get_height());

			renderer->get_active_camera()->set_aspect_ratio(float(width) / height);

			glViewport(0, 0, width, height);

			// Para cada componente:
			// 		Aplicarle el transform de la entidad

			// Modelo 
			for (auto& model_component : model_components)
			{
				Matrix44 transform_matrix = model_component.second->owner->get_component<Transform_Component>()->get_transform_matrix();
				model_component.second->model->set_transformation(transform_matrix);
			}

			// Luz 
			for (auto& light_component : light_components)
			{
				Matrix44 transform_matrix = light_component.second->owner->get_component<Transform_Component>()->get_transform_matrix();
				light_component.second->model->set_transformation(transform_matrix);
			}

			// Cámara 
			for (auto& camera_component : camera_components)
			{
				Matrix44 transform_matrix = camera_component.second->owner->get_component<Transform_Component>()->get_transform_matrix();
				camera_component.second->model->set_transformation(transform_matrix);
			}

			// Actualizar la visibilidad cuando sea necesario
			for (auto& model_component : model_components)
			{
				if(model_visiblity_components[model_component.first] != model_component.second->visible)
					set_visible_model_component(model_component.second, model_component.second->visible);
			}

			//...  

			// Limpiamos la pantalla
			window->clear();

			// Renderizamos el contenido
			renderer->render();

			// Cambiamos de buffer
			window->swap_buffers();
		}

	}

}