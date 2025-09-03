
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
#include "../headers/Rigid_Body_2D_Component.hpp"

// C++
#include <memory>
#include <vector>
#include <map>

// Box2D
class b2ContactListener;
class b2Contact;
class b2Body;
class b2World;

namespace Engine
{
	class Entity;
	using namespace Components;

	namespace Tasks
	{
		// alias
		using Contact = b2Contact;
		class Contact_Listener_Box_2D;

		class Contact_Listener_2D
		{
		private:
			bool is_trigger(std::shared_ptr<Rigid_Body_2D_Component> rigid_body, std::shared_ptr<Rigid_Body_2D_Component> other_rigid_body);
			Entity* get_entity(uintptr_t pointer);

			void send_contact(b2Body* current_body, b2Body* other_body);
			void send_end_contact(b2Body* body, b2Body* other_body);

		public:

			Contact_Listener_2D(b2World* given_physics2d);
			~Contact_Listener_2D() = default;

			// cuando llamamos a step puede que recibamos llamadas a estos métodos.
			// box2d invocara automaticamente 

			// obtener la fixtures, y obtener el body a y el body b y de eso obtener el userdata
			// a partir de user data saber del vector rigid_bodies que rigids esta tocando.
			// userData == 0 return
			void begin_contact(Contact* contact);
			void end_contact(Contact* contact);
		};
	}

}