
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

#include "Rigid_Body_3D_Component.hpp"
#include "Trigger_3D_Component.hpp"

// C++
#include <memory>
#include <vector>
#include <map>
#include <unordered_set>
#include <set>


// Forward Declarations
class btRigidBody;
class btGhostObject;
struct btDefaultMotionState;
class btBoxShape;
class btSphereShape;
class btCollisionShape;
class btDiscreteDynamicsWorld;
class btCollisionObject;


namespace Engine
{
	class Entity;
	using namespace Components;

	namespace Tasks
	{
		using Rigidbody = btRigidBody;
		using GhostObject = btGhostObject;
		using DefaultMotion = btDefaultMotionState;
		using BoxShape = btBoxShape;
		using SphereShape = btSphereShape;
		using CollisionShape = btCollisionShape;
		using DiscreteDynamicWord = btDiscreteDynamicsWorld;

		using CollisionPair = std::pair<const btCollisionObject*, const btCollisionObject*>;
		using CollisionPairs = std::set<CollisionPair>;

		class Contact_Listener_3D
		{

		private:

			DiscreteDynamicWord* world;
			CollisionPairs previous_collisions;
			std::map<GhostObject*, std::unordered_set<btCollisionObject*>> previous_overlappings;

		private:

			bool is_trigger(const CollisionPair& pair);

			void add_collision_pair(CollisionPairs& collision_pairs, const btCollisionObject* obj_a, const btCollisionObject* obj_b);
			void detect_collisions();
			void detect_triggers();

			void send_trigger(const CollisionPair& collision_pair);
			void send_end_trigger(const CollisionPair& collision_pair);

			void send_contact(const CollisionPair& collision_pair);
			void send_end_contact(const CollisionPair& collision_pair);

			void send_ghost(btCollisionObject* collision_object, btGhostObject* ghost_object);
			void send_end_ghost(btCollisionObject* collision_object, btGhostObject* ghost_object);

		public:

			Contact_Listener_3D(DiscreteDynamicWord* given_world);
			~Contact_Listener_3D() = default;

		

			void update(float deltaTime);
		};
	}

}