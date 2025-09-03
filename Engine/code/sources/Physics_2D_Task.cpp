
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include "../headers/Physics_2D_Task.hpp"

#include "../headers/Transform_Component.hpp"
#include "../headers/Entity.hpp"

#include "box2d/box2d.h"

namespace Engine
{

	namespace Tasks
	{

		Physics_2D_Task::Physics_2D_Task(unsigned given_priority) : Task(given_priority)
		{
			physics_world = std::make_shared<b2World>(b2Vec2(0, -10.f));
			contact_listener = std::make_unique<Contact_Listener_2D>(physics_world.get());
		}

		Physics_2D_Task::~Physics_2D_Task()
		{
			// default, to call the unique_ptr physicis_world deleter.
		}

		void Physics_2D_Task::create_rigid_body(std::shared_ptr<Rigid_Body_2D_Component> rigid_body)
		{
			b2BodyDef body_definition;

			// Establecer userdata
			if(rigid_body->owner) body_definition.userData.pointer = reinterpret_cast<uintptr_t>(rigid_body->owner);

			b2Body* b2body = physics_world->CreateBody(&body_definition);
			auto body = std::make_shared<Body_2D>(b2body);
			rigid_body->set_body(body);
			rigid_bodies.push_back(rigid_body);
		}

		void Physics_2D_Task::create_revolute_joint(std::shared_ptr<Revolute_Joint_2D_Component> revolute_joint)
		{
			b2RevoluteJointDef revolute_joint_def;
			revolute_joint_def.bodyA = revolute_joint->get_body_a()->get();
			revolute_joint_def.bodyB = revolute_joint->get_body_b()->get();

			auto anchor_a = revolute_joint->get_anchor_a();
			auto anchor_b = revolute_joint->get_anchor_b();
			revolute_joint_def.localAnchorA.Set(anchor_a.x, anchor_a.y);
			revolute_joint_def.localAnchorB.Set(anchor_b.x, anchor_b.y);
			revolute_joint_def.collideConnected = false;

			b2RevoluteJoint* joint = dynamic_cast<b2RevoluteJoint*>(physics_world->CreateJoint(&revolute_joint_def));
			revolute_joint->set_joint(joint);

			revolute_joints.push_back(revolute_joint);
		}

		void Physics_2D_Task::execute(float deltaTime)
		{
			physics_world->Step(deltaTime, 8, 4);

			for (auto& rigid_body : rigid_bodies)
			{
				auto rigid_transform = rigid_body->get_transform();
				auto transform = rigid_body->owner->get_component<Transform_Component>();

				// ver si funciona correctamente al utilizar rigidbodys en entidades que tienen padre.
				Vector2f parent_transform = transform->get_position() - transform->position;
				float parent_rotation = transform->get_rotation().z - transform->rotation.z;

				transform->position.x = std::get<0>(rigid_transform).x - parent_transform.x;
				transform->position.y = std::get<0>(rigid_transform).y - parent_transform.y;
				transform->rotation.z = std::get<1>(rigid_transform) - parent_rotation;
			}
		}

	}

}

