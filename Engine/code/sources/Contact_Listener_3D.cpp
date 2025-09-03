
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#include <btBulletDynamicsCommon.h>
#include <BulletCollision/CollisionDispatch/btGhostObject.h>
#include "../headers/Contact_Listener_3D.hpp"
#include "../headers/Entity.hpp"

namespace Engine::Tasks
{
    Contact_Listener_3D::Contact_Listener_3D(DiscreteDynamicWord* given_world)
    {
        world = given_world;
    }

    bool Contact_Listener_3D::is_trigger(const CollisionPair& pair)
    {
        return pair.first->getCollisionFlags() & btCollisionObject::CF_NO_CONTACT_RESPONSE ||
            pair.second->getCollisionFlags() & btCollisionObject::CF_NO_CONTACT_RESPONSE;
    }

    void Contact_Listener_3D::add_collision_pair(CollisionPairs& collision_pairs, const btCollisionObject* obj_a, const btCollisionObject* obj_b)
    {
        CollisionPair pair = std::make_pair(obj_a, obj_b);
        collision_pairs.insert(pair);
    }

    void Contact_Listener_3D::send_contact(const CollisionPair& collision_pair)
    {
        Entity* entity = static_cast<Entity*>(collision_pair.first->getUserPointer());
        Entity* other_entity = static_cast<Entity*>(collision_pair.second->getUserPointer());

        if (entity && other_entity)
        {
            auto rigid_body = entity->get_component<Rigid_Body_3D_Component>();
            auto other_rigid_body = other_entity->get_component<Rigid_Body_3D_Component>();

            auto controller = entity->get_component<Control_Component>();
            auto other_controller = other_entity->get_component<Control_Component>();

            if (controller)
            {
                controller->on_collision_enter_3d(other_rigid_body.get());
            }
            else if (other_controller)
            {
                other_controller->on_collision_enter_3d(rigid_body.get());
            }
        }
    }

    void Contact_Listener_3D::send_end_contact(const CollisionPair& collision_pair)
    {
        Entity* entity = static_cast<Entity*>(collision_pair.first->getUserPointer());
        Entity* other_entity = static_cast<Entity*>(collision_pair.second->getUserPointer());

        if (entity && other_entity)
        {
            auto rigid_body = entity->get_component<Rigid_Body_3D_Component>();
            auto other_rigid_body = other_entity->get_component<Rigid_Body_3D_Component>();

            auto controller = entity->get_component<Control_Component>();
            auto other_controller = other_entity->get_component<Control_Component>();

            if (controller)
            {
                controller->on_collision_exit_3d(other_rigid_body.get());
            }
            else if (other_controller)
            {
                other_controller->on_collision_exit_3d(rigid_body.get());
            }
        }
    }

    void Contact_Listener_3D::send_trigger(const CollisionPair& collision_pair)
    {
        Entity* entity = static_cast<Entity*>(collision_pair.first->getUserPointer());
        Entity* other_entity = static_cast<Entity*>(collision_pair.second->getUserPointer());

        if (entity && other_entity)
        {
            auto rigid_body = entity->get_component<Rigid_Body_3D_Component>();
            auto other_rigid_body = other_entity->get_component<Rigid_Body_3D_Component>();

            auto controller = entity->get_component<Control_Component>();
            auto other_controller = other_entity->get_component<Control_Component>();

            if (controller)
            {
                controller->on_trigger_enter_3d(other_rigid_body.get());
            }

            if (other_controller)
            {
                other_controller->on_trigger_enter_3d(rigid_body.get());
            }
        }
    }

    void Contact_Listener_3D::send_end_trigger(const CollisionPair& collision_pair)
    {
        Entity* entity = static_cast<Entity*>(collision_pair.first->getUserPointer());
        Entity* other_entity = static_cast<Entity*>(collision_pair.second->getUserPointer());

        if (entity && other_entity)
        {
            auto rigid_body = entity->get_component<Rigid_Body_3D_Component>();
            auto other_rigid_body = other_entity->get_component<Rigid_Body_3D_Component>();

            auto controller = entity->get_component<Control_Component>();
            auto other_controller = other_entity->get_component<Control_Component>();

            if (controller)
            {
                controller->on_trigger_exit_3d(other_rigid_body.get());
            }

            if (other_controller)
            {
                other_controller->on_trigger_exit_3d(rigid_body.get());
            }
        }
    }

    void Contact_Listener_3D::send_ghost(btCollisionObject* collision_object, btGhostObject* ghost_object)
    {
        Entity* entity = static_cast<Entity*>(collision_object->getUserPointer());
        Entity* other_entity = static_cast<Entity*>(ghost_object->getUserPointer());

        if (entity && other_entity)
        {
            auto rigid_body = entity->get_component<Trigger_3D_Component>();
            auto other_rigid_body = other_entity->get_component<Rigid_Body_3D_Component>();

            auto controller = entity->get_component<Control_Component>();
            if (!controller) return;

            controller->on_trigger_enter_3d(other_rigid_body.get());
        }
    }

    void Contact_Listener_3D::send_end_ghost(btCollisionObject* collision_object, btGhostObject* ghost_object)
    {
        Entity* entity = static_cast<Entity*>(collision_object->getUserPointer());
        Entity* other_entity = static_cast<Entity*>(ghost_object->getUserPointer());

        if (entity && other_entity)
        {
            auto rigid_body = entity->get_component<Trigger_3D_Component>();
            auto other_rigid_body = other_entity->get_component<Rigid_Body_3D_Component>();

            auto controller = entity->get_component<Control_Component>();
            if (!controller) return;

            controller->on_trigger_exit_3d(other_rigid_body.get());
        }
    }

    void Contact_Listener_3D::detect_collisions()
    {
        CollisionPairs current_collisions;

        int numManifolds = world->getDispatcher()->getNumManifolds();
        for (int i = 0; i < numManifolds; i++)
        {
            btPersistentManifold* contact_manifold = world->getDispatcher()->getManifoldByIndexInternal(i);
            const btCollisionObject* collision_object_a = contact_manifold->getBody0();
            const btCollisionObject* collision_object_b = contact_manifold->getBody1();

            int num_contacts = contact_manifold->getNumContacts();
            if (num_contacts > 0)
            {
                add_collision_pair(current_collisions, collision_object_a, collision_object_b);
            }
        }

        // Detectar nuevas colisiones
        for (const auto& pair : current_collisions) 
        {
            if (previous_collisions.find(pair) == previous_collisions.end()) 
            {
                if (is_trigger(pair))
                {
                    send_trigger(pair);
                }
                else
                {
                    send_contact(pair);
                }
            }
        }

        // Detectar colisiones que han terminado
        for (const auto& pair : previous_collisions) 
        {
            if (current_collisions.find(pair) == current_collisions.end())
            {
                if (is_trigger(pair))
                {
                    send_end_trigger(pair);
                }
                else
                {
                    send_end_contact(pair);
                }
            }
        }

        // Actualizar el conjunto de colisiones previas
        previous_collisions = std::move(current_collisions);
    }

    void Contact_Listener_3D::detect_triggers()
    {
        btCollisionObjectArray& collision_objects = world->getCollisionObjectArray();
        int num_objects = collision_objects.size();

        for (int i = 0; i < num_objects; ++i)
        {
            btCollisionObject* collision_object = collision_objects[i];
            int collision_type = collision_object->getUserIndex();
            
            // Verifica si el objeto actual es un btGhostObject
            if (!collision_object || collision_type != btCollisionObject::CO_GHOST_OBJECT) continue;

            btGhostObject* ghost_object = static_cast<btGhostObject*>(collision_object);

            // Obtener los objetos overlapeando actualmente con el ghostObject
            std::unordered_set<btCollisionObject*> current_overlappings;

            int numOverlapping = ghost_object->getNumOverlappingObjects();
            for (int i = 0; i < numOverlapping; ++i)
            {
                btCollisionObject* overlappingObject = ghost_object->getOverlappingObject(i);
                current_overlappings.insert(overlappingObject);
            }

            // Comparar con los objetos que estaban overlapeando en el frame anterior
            for (auto& prev_object : previous_overlappings[ghost_object])
            {
                // Si prev_object estaba overlapeando pero no está en currentOverlappings, terminó el overlapping
                if (current_overlappings.find(prev_object) == current_overlappings.end())
                {
                    send_end_ghost(prev_object, ghost_object);
                }
            }

            for (auto& curr_object : current_overlappings)
            {
                // Si curr_object está en current_overlappings pero no estaba en previousOverlappings, empezó el overlapping
                if (previous_overlappings[ghost_object].find(curr_object) == previous_overlappings[ghost_object].end())
                {
                    send_ghost(curr_object, ghost_object);
                }
            }

            // Actualizar previous_overlappings con los overlappings actuales
            previous_overlappings[ghost_object] = std::move(current_overlappings);
        }
    }

    void Contact_Listener_3D::update(float deltaTime)
    {
        detect_collisions();
        detect_triggers();
    }

}