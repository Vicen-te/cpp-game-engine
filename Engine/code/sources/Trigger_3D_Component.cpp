
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include <btBulletDynamicsCommon.h>
#include <BulletCollision/CollisionDispatch/btGhostObject.h>
#include "../headers/Trigger_3D_Component.hpp"

namespace Engine::Components
{
	std::shared_ptr<SphereShape> Trigger_3D_Component::create_sphere(std::shared_ptr<Body_3D_Shape> given_shape)
	{
		std::shared_ptr<Sphere_3D_Shape> given_sphere_shape = std::dynamic_pointer_cast<Sphere_3D_Shape>(given_shape);

		// default
		std::shared_ptr<SphereShape> sphere_shape = std::make_shared<SphereShape>(given_sphere_shape->radius);

		return sphere_shape;
	}

	std::shared_ptr<BoxShape> Trigger_3D_Component::create_box(std::shared_ptr<Body_3D_Shape> given_shape)
	{
		std::shared_ptr<Box_3D_Shape> given_box_shape = std::dynamic_pointer_cast<Box_3D_Shape>(given_shape);

		// default
		std::shared_ptr<BoxShape> box_shape = std::make_shared<BoxShape>
			(btVector3(given_box_shape->dimension.x, given_box_shape->dimension.y, given_box_shape->dimension.z));

		return box_shape;
	}

	Trigger_3D_Component::Trigger_3D_Component()
	{
		ghost_object = nullptr;
		world = nullptr;

	}

	Trigger_3D_Component::~Trigger_3D_Component()
	{

	}

	void Trigger_3D_Component::set_world(DiscreteDynamicWord* given_world)
	{
		world = given_world;
	}

	void Trigger_3D_Component::create_shape(std::shared_ptr<Body_3D_Shape> given_shape, Vector3f position)
	{
		body_shape = given_shape;

		switch (given_shape->get_type())
		{
			case Body_3D_Shape::Type::sphere:
			{
				shape = create_sphere(given_shape);
				break;
			}

			case Body_3D_Shape::Type::box:
			{
				shape = create_box(given_shape);
				break;
			}
		}

		ghost_object = std::make_shared<btGhostObject>();

		ghost_object->setCollisionShape(shape.get());
		ghost_object->setUserIndex(btCollisionObject::CO_GHOST_OBJECT);

		// Configurar flags y filtros de colisión
		// btBroadphaseProxy::DefaultFilter -> default
		ghost_object->setCollisionFlags(btCollisionObject::CF_NO_CONTACT_RESPONSE);

		// Set transform
		btVector3 bt_position(position.x, position.y, position.z);

		btTransform bt_transform;
		bt_transform.setIdentity();
		bt_transform.setOrigin(bt_position);
		ghost_object->setWorldTransform(bt_transform);

		// Configurar filtros de colisión para el objeto fantasma
		int group = btBroadphaseProxy::SensorTrigger;
		int collides_with = btBroadphaseProxy::AllFilter ^ btBroadphaseProxy::SensorTrigger;

		world->addCollisionObject(ghost_object.get(), group, collides_with);

		int numOverlapping = ghost_object->getNumOverlappingObjects();

		//world->addCollisionObject(ghost_object.get(), group, mask);
		set_owner(owner);
	}

	void Trigger_3D_Component::set_owner(Entity* entity)
	{
		ghost_object->setUserPointer(entity);
	}

	Entity* Engine::Components::Trigger_3D_Component::get_owner()
	{
		return static_cast<Entity*>(ghost_object->getUserPointer());
	}

}