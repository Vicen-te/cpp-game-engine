
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

// Headers
// Custom
#include "../headers/Scene.hpp"
#include "../headers/Entity.hpp"


namespace Engine
{
	Scene* Scene::scene = nullptr;

	Scene::Scene(Window* window) 
	:
		window(window),
		input_task(this, 1),
		message_dispatcher(2),
		collider_task(3),
		physics_2d_task(4),
		physics_3d_task(5),
		particle_task(6),
		control_task(7),
		render_task(window, 8)
	{
		kernel.add(input_task);
		kernel.add(message_dispatcher);
		kernel.add(collider_task);
		kernel.add(physics_2d_task);
		kernel.add(physics_3d_task);
		kernel.add(particle_task);
		kernel.add(control_task);
		kernel.add(render_task);
	}

	void Scene::hide_entity(Entity* entity, bool hide)
	{
		render_task.hide_component(entity->get_component<Model_Component>());
		std::shared_ptr<Cube_Collider> cube_component = entity->get_component<Cube_Collider>();
		if (cube_component != nullptr) cube_component->enable = hide;
	}

	void Scene::update_physics_2d_transform(std::shared_ptr<Rigid_Body_2D_Component> rigid_body)
	{
		auto transform = rigid_body->owner->get_component<Transform_Component>();
		if (transform) rigid_body->set_transform(transform->get_position(), transform->get_rotation().z);
	}

	void Scene::update_physics_3d_transform(std::shared_ptr<Rigid_Body_3D_Component> rigid_body)
	{
		auto transform = rigid_body->owner->get_component<Transform_Component>();
		if (transform) rigid_body->set_transform_radians(transform->get_position(), transform->get_rotation());
	}
}
