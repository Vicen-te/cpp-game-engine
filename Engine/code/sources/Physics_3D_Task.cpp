
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License

#include <btBulletDynamicsCommon.h>
#include "../headers/Physics_3D_Task.hpp"
#include "../headers/Transform_Component.hpp"
#include "../headers/Entity.hpp"
#include <iostream>

namespace Engine::Tasks
{
    Physics_3D_Task::Physics_3D_Task(unsigned priority) : Task(priority)
	{
        // Collision configuration contains default setup for memory, collision setup.
        // Advanced users can create their own configuration.
        collisionConfiguration = std::make_shared<btDefaultCollisionConfiguration>();

        // Use the default collision dispatcher. For parallel processing you can use a diffent dispatcher (see Extras/BulletMultiThreaded).
        collisionDispatcher = std::make_shared<btCollisionDispatcher>(collisionConfiguration.get());

        // btDbvtBroadphase is a good general purpose broadphase. You can also try out btAxis3Sweep.
        overlappingPairCache = std::make_shared<btDbvtBroadphase>();

        // The default constraint solver. For parallel processing you can use a different solver (see Extras/BulletMultiThreaded).
        constraintSolver = std::make_shared<btSequentialImpulseConstraintSolver>();

        // Create and configure the physiscs world:
        dynamics_world = std::make_unique< btDiscreteDynamicsWorld >(collisionDispatcher.get(), overlappingPairCache.get(), constraintSolver.get(), collisionConfiguration.get());

        // default gravity
        dynamics_world->setGravity(btVector3(0, -10, 0));

        // contact listener.
        contact_listener = std::make_unique<Contact_Listener_3D>(dynamics_world.get());
	}

    void Physics_3D_Task::set_gravity(Vector3f value)
    {
        dynamics_world->setGravity(btVector3(value.x, value.y, value.z));
    }

    void Physics_3D_Task::add_rigid_body(std::shared_ptr<Rigid_Body_3D_Component> rigid_body)
    {
        rigid_body->set_world(dynamics_world.get());
        rigid_bodies.push_back(rigid_body);
    }

    void Physics_3D_Task::add_trigger(std::shared_ptr<Trigger_3D_Component> trigger)
    {
        trigger->set_world(dynamics_world.get());
        triggers.push_back(trigger);
    }

    void Physics_3D_Task::add_hinge_constraint(std::shared_ptr<Hinge_Constraint_3D_Component> hinge_constraint)
    {
        hinge_constraint->set_world(dynamics_world.get());
        hinge_constraints.push_back(hinge_constraint);
    }

    void Physics_3D_Task::add_generic_constraint(std::shared_ptr<Generic_Constraint_3D_Component> generic_constraint)
    {
        generic_constraint->set_world(dynamics_world.get());
        generic_constraints.push_back(generic_constraint);
    }

    void Physics_3D_Task::add_slider_constraint(std::shared_ptr<Slider_Constraint_3D_Component> slider_constraint)
    {
        slider_constraint->set_world(dynamics_world.get());
        slider_constraints.push_back(slider_constraint);
    }

    void Physics_3D_Task::add_vehicle(std::shared_ptr<Vehicle_3D_Component> vehicle)
    {
        vehicle->set_world(dynamics_world.get());
        vehicles.push_back(vehicle);
    }

    void Physics_3D_Task::execute(float deltaTime)
    {
        // Perform the simutlation
        dynamics_world->stepSimulation(deltaTime); //< 1.f / 60.f for testing

        dynamics_world->performDiscreteCollisionDetection();

        // detectar colisiones:
        contact_listener->update(deltaTime);

        // vehicles
        for (auto& vehicle : vehicles)
        {
            vehicle->update(deltaTime);
        }

        // aplicar las matrices de transformación de los cuerpos rígidos
        // al transform de las entidades a las que pertenecen:

        for (auto& rigid_body : rigid_bodies)
        {
            Vector3f position = rigid_body->get_position();
            Vector3f rotation = rigid_body->get_rotation();

            auto transform = rigid_body->owner->get_component<Transform_Component>();

            Vector3f parent_position = transform->get_position() - transform->position;
            Vector3f parent_rotation = transform->get_rotation() - transform->rotation;

            transform->position = position - parent_position;
            transform->rotation = rotation - parent_rotation;
            //transform->rotation = Vector3f(rotation.y, rotation.z, rotation.x);

           /* printf("position: %f, %f, %f\n", position.x, position.y, position.z);
            printf("rigid_body mass: %f\n", rigid_body->get_mass());*/

            //// Set position
            //btVector3 bt_position(position.x, position.y, position.z);

            //// Set rotation
            //float radians_x = rotation.x * (180 / std::numbers::pi);
            //float radians_y = rotation.y * (180 / std::numbers::pi);
            //float radians_z = rotation.z * (180 / std::numbers::pi);
            //btQuaternion bt_rotation(radians_x, radians_y, radians_z);

            //// Set transform
            //btTransform physics_transform;
            //physics_transform.setIdentity();
            //physics_transform.setRotation(bt_rotation);
            //physics_transform.setOrigin(bt_position);

            //glm::mat4 graphics_transform;
            //physics_transform.getOpenGLMatrix(glm::value_ptr(graphics_transform));

        }
    }

    void Physics_3D_Task::finalize()
    {

    }

    Physics_3D_Task::~Physics_3D_Task()
    {
        dynamics_world.reset();
    }

}