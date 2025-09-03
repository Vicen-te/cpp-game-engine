
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Scene.hpp"
#include "Transform_Component.hpp"
#include "Revolute_Joint_2D_Component.hpp"
#include "Particle_Properties.hpp"
#include "Particle.hpp"

namespace Engine
{
	using namespace Components;

	class Entity // Actor, GameObject
	{
        // Utilizar un código hash.
		std::string id = "";

		// string: identificador de componente (nombre de componente)
		std::map <std::string, std::shared_ptr<Component>> components;

		Scene* scene;

	public:

		Entity(std::string id) : id(id) 
		{
			scene = Scene::scene;
		}

		const std::string get_id() const
		{
			return id;
		}

		void set_parent(Entity& child)
		{
			std::shared_ptr< Transform_Component > owner_model_component = get_component<Transform_Component>();
			std::shared_ptr< Transform_Component > child_model_component = child.get_component<Transform_Component>();
			owner_model_component->parent = child_model_component.get();
		}

		template<typename T>
		void add_component(const std::string& id, const std::shared_ptr<T> subclass_component)
		{
			auto component = std::static_pointer_cast<Component>(subclass_component);
			component->owner = this;
			components[id] = component;
		}

	private:

		template<typename T>
		inline void set_component(const std::string& id, std::shared_ptr<T> subclass_component)
		{
			auto component = std::static_pointer_cast<Component>(subclass_component);
			component->owner = this;
			components[id] = component;
		}

	public:
		
		std::string& get_id() { return id; }
		// Scene* get_scene() const { return scene; }

		template<typename T>
		inline std::shared_ptr<T> add_component(const std::string& id)
		{
			auto subclass_component = std::make_shared<T>();
			set_component(id, subclass_component);
			scene->add_component<T>(subclass_component);
			return subclass_component;
		}
		
		template<>
		inline std::shared_ptr<Transform_Component> add_component(const std::string& id)
		{
			auto subclass_component = std::make_shared<Transform_Component>();
			set_component(id, subclass_component);
			return subclass_component;
		}

		template<>
		inline std::shared_ptr<Particle> add_component(const std::string& id)
		{
			auto subclass_component = std::make_shared<Particle>(get_component<Transform_Component>());
			set_component(id, subclass_component);
			return subclass_component;
		}

		template<typename T>
		inline std::shared_ptr<T> add_component(const std::string& id, const std::string& path)
		{
			auto subclass_component = std::make_shared<T>(path);
			set_component(id, subclass_component);
			scene->add_component<T>(subclass_component);
			return subclass_component;
		}

		// 2d joints
		template<typename T>
		inline std::shared_ptr<T> add_component
		(
			const std::string& id, 
			std::shared_ptr<Rigid_Body_2D_Component> rb_a, 
			std::shared_ptr<Rigid_Body_2D_Component> rb_b,
			Vector2f anchor_a,
			Vector2f anchor_b
		)
		{
			auto subclass_component = std::make_shared<T>(rb_a, rb_b, anchor_a, anchor_b);
			set_component(id, subclass_component);
			scene->add_component<T>(subclass_component);
			return subclass_component;
		}

		// emitters
		template<typename T>
		inline std::shared_ptr<T> add_component
		(
			const std::string& id,
			Particle_Properties properties,
			Emitter_Update emitter_update
		)
		{
			auto subclass_component = std::make_shared<T>(scene, properties, emitter_update);
			set_component(id, subclass_component);
			scene->add_component<T>(subclass_component);
			return subclass_component;
		}

        // crear metodo con revolute_joint
        // crear una clase body, y pasarle en el constructor el box2d en physics
        // esta clase es la que se le pase despues al entity para su creación.

		template<typename T>
		std::shared_ptr<T> get_component()
		{
			for (auto& component : components)
			{
				auto cast_component = std::dynamic_pointer_cast<T>(component.second);
				if (cast_component != nullptr) return cast_component;
			}
			return nullptr;
		}

		template<typename T>
		const std::shared_ptr<T> get_component() const
		{
			for (auto& component : components)
			{
				auto cast_component = std::dynamic_pointer_cast<T>(component.second);
				if (cast_component != nullptr) return cast_component;
			}
			return nullptr;
		}

		const std::vector<std::shared_ptr<Component>> get_components() const
		{
			std::vector<std::shared_ptr<Component>> components;
			for (auto& component : components)
			{
				components.push_back(component);
			}

			return components;
		}

		// Not tested
		void remove_component_by_id(const std::string& id)
		{
			components[id]->owner = nullptr;
			components[id].reset();
			components.erase(id);
		}

		// Not tested
		template<typename T>
		std::shared_ptr<T> get_component_by_id(const std::string& id)
		{
			std::map <std::string, std::shared_ptr<Component>>::iterator item;

			do
			{
				item = components.find(id);
				auto cast_component = std::dynamic_pointer_cast<T>(*item);
				if (cast_component != nullptr) return cast_component;
			} while (item != components.end());

			return nullptr;
		}

		Component* get_component_by_id(const std::string& id)
		{
			auto item = components.find(id); // retorna un iterador que se comporta como un puntero 
			if (item != components.end())
			{
				return item->second.get();
			}
			return nullptr;
		}
	
	};

}
