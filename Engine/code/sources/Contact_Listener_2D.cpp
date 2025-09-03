
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include "../headers/Contact_Listener_2D.hpp"
#include "../headers/Control_Component.hpp"
#include "../headers/Entity.hpp"

#include <Box2D/Box2D.h>

namespace Engine::Tasks
{
	class Contact_Listener_Box_2D : public b2ContactListener
	{
		Contact_Listener_2D* contact_listener;
	private:
		void BeginContact(b2Contact* contact) override
		{ 
			contact_listener->begin_contact(contact);
		}

		void EndContact(b2Contact* contact) override
		{ 
			contact_listener->end_contact(contact);
		}

	public:
		Contact_Listener_Box_2D(Contact_Listener_2D* given_contact_listener) : contact_listener(given_contact_listener){}
		~Contact_Listener_Box_2D() = default;
	};

	bool Contact_Listener_2D::is_trigger(std::shared_ptr<Rigid_Body_2D_Component> rigid_body, std::shared_ptr<Rigid_Body_2D_Component> other_rigid_body)
	{
		b2Body* b2body = rigid_body->get_body()->get();
		b2Body* other_b2body = other_rigid_body->get_body()->get();

		return b2body->GetFixtureList()[0].IsSensor() || other_b2body->GetFixtureList()[0].IsSensor();
	}

	Entity* Contact_Listener_2D::get_entity(uintptr_t pointer)
	{
		return reinterpret_cast<Entity*>(pointer);
	}

	void Contact_Listener_2D::send_contact(b2Body* body, b2Body* other_body)
	{
		uintptr_t pointer = body->GetUserData().pointer;
		uintptr_t other_pointer = other_body->GetUserData().pointer;

		if (pointer && other_pointer)
		{
			auto entity = get_entity(pointer);
			auto other_entity = get_entity(other_pointer);

			auto rigid_body = entity->get_component<Rigid_Body_2D_Component>();
			auto other_rigid_body = other_entity->get_component<Rigid_Body_2D_Component>();

			std::string id = rigid_body->owner->get_id();
			std::string other_id = other_rigid_body->owner->get_id();

			auto controller = entity->get_component<Control_Component>();
			if (!controller) return;
			if (is_trigger(rigid_body, other_rigid_body))
			{
				// method1 
				controller->on_trigger_enter_2d(other_rigid_body->get_body().get());
			}
			else
			{
				// method2 
				controller->on_collision_enter_2d(other_rigid_body->get_body().get());
			}
		}
	}

	void Contact_Listener_2D::send_end_contact(b2Body* body, b2Body* other_body)
	{
		uintptr_t pointer = body->GetUserData().pointer;
		uintptr_t other_pointer = body->GetUserData().pointer;

		if (pointer && other_pointer)
		{
			auto entity = get_entity(pointer);
			auto other_entity = get_entity(other_pointer);

			auto rigid_body = entity->get_component<Rigid_Body_2D_Component>();
			auto other_rigid_body = other_entity->get_component<Rigid_Body_2D_Component>();

			auto controller = entity->get_component<Control_Component>();
			if (!controller) return;
			if (is_trigger(rigid_body, other_rigid_body))
			{
				// method1 
				controller->on_trigger_exit_2d(other_rigid_body->get_body().get());
			}
			else
			{
				// method2 
				controller->on_collision_exit_2d(other_rigid_body->get_body().get());
			}
		}
	}

	void Contact_Listener_2D::begin_contact(Contact* contact)
	{
		b2Body* contact_body_a = contact->GetFixtureA()->GetBody();
		b2Body* contact_body_b = contact->GetFixtureB()->GetBody();
		send_contact(contact_body_a, contact_body_b);
		send_contact(contact_body_b, contact_body_a);
	}

	void Contact_Listener_2D::end_contact(Contact* contact)
	{
		b2Body* contact_body_a = contact->GetFixtureA()->GetBody();
		b2Body* contact_body_b = contact->GetFixtureB()->GetBody();
		send_end_contact(contact_body_a, contact_body_b);
		send_end_contact(contact_body_b, contact_body_a);
	}

	Contact_Listener_2D::Contact_Listener_2D(b2World* given_b2world)
	{
		Contact_Listener_Box_2D* contactlistener = new Contact_Listener_Box_2D(this);
		b2ContactListener* b2contactlistener = static_cast<b2ContactListener*>(contactlistener);
		given_b2world->SetContactListener(b2contactlistener);
	}

	//Contact_Listener::~Contact_Listener()
	//{
	//	// destroy b2ContactListener
	//}
}
