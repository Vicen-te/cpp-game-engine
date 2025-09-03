
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
// C++
#include <memory>
#include <vector>
#include <map>

// Custom
#include "Task.hpp"
#include "maths.hpp"
#include "Rigid_Body_3D_Component.hpp"
#include "Hinge_Constraint_3D_Component.hpp"
#include "Vehicle_3D_Component.hpp"
#include "Generic_Constraint_3D_Component.hpp"
#include "Slider_Constraint_3D_Component.hpp"
#include "Contact_Listener_3D.hpp"
#include "Trigger_3D_Component.hpp"

// Forward Declarations
class btDiscreteDynamicsWorld;
class btDefaultCollisionConfiguration;
class btCollisionDispatcher;
struct btDbvtBroadphase;
class btSequentialImpulseConstraintSolver;


namespace Engine
{
    using namespace Math;
    using namespace Components;

    using DiscreteDynamicWord = btDiscreteDynamicsWorld;
    using DefaultCollisionConfiguration = btDefaultCollisionConfiguration;
    using CollisionDispatcher = btCollisionDispatcher;
    using Broadphase = btDbvtBroadphase;
    using SequentialImpulseConstraintSolver = btSequentialImpulseConstraintSolver;

    namespace Tasks
    {

        class Physics_3D_Task : public Task
        {

        private:

            std::shared_ptr <DefaultCollisionConfiguration> collisionConfiguration;
            std::shared_ptr <CollisionDispatcher> collisionDispatcher;
            std::shared_ptr <Broadphase> overlappingPairCache;
            std::shared_ptr <SequentialImpulseConstraintSolver> constraintSolver;

            std::shared_ptr <Contact_Listener_3D> contact_listener;

            std::unique_ptr< DiscreteDynamicWord > dynamics_world;
            std::vector<std::shared_ptr<Rigid_Body_3D_Component>> rigid_bodies;
            std::vector<std::shared_ptr<Hinge_Constraint_3D_Component>> hinge_constraints;
            std::vector<std::shared_ptr<Vehicle_3D_Component>> vehicles;
            std::vector<std::shared_ptr<Generic_Constraint_3D_Component>> generic_constraints;
            std::vector<std::shared_ptr<Slider_Constraint_3D_Component>> slider_constraints;
            std::vector<std::shared_ptr<Trigger_3D_Component>> triggers;

            
            // std::vector< int > collision_flags;

        private:

            void add_vehicle(std::shared_ptr<Vehicle_3D_Component> vehicle);
            void add_rigid_body(std::shared_ptr<Rigid_Body_3D_Component> rigid_body);
            void add_trigger(std::shared_ptr<Trigger_3D_Component> trigger);
            void add_hinge_constraint(std::shared_ptr<Hinge_Constraint_3D_Component> hinge_constraint);
            void add_generic_constraint(std::shared_ptr<Generic_Constraint_3D_Component> generic_constraint);
            void add_slider_constraint(std::shared_ptr<Slider_Constraint_3D_Component> slider_constraint);

        public:

            Physics_3D_Task(unsigned given_priority);
            ~Physics_3D_Task();

            void set_gravity(Vector3f value);

            void execute(float deltaTime) override;
            void finalize() override;

            template <typename T>
            inline void create_component(std::shared_ptr<T> physics) { }

            template <>
            inline void create_component(std::shared_ptr<Vehicle_3D_Component> vehicle)
            {
                add_vehicle(vehicle);
            }

            template <>
            inline void create_component(std::shared_ptr<Rigid_Body_3D_Component> rigid_body)
            {
                add_rigid_body(rigid_body);
            }

            template <>
            inline void create_component(std::shared_ptr<Trigger_3D_Component> trigger)
            {
                add_trigger(trigger);
            }

            template <>
            inline void create_component(std::shared_ptr<Hinge_Constraint_3D_Component> hinge_constraint)
            {
                add_hinge_constraint(hinge_constraint);
            }

            template <>
            inline void create_component(std::shared_ptr<Generic_Constraint_3D_Component> generic_constraint)
            {
                add_generic_constraint(generic_constraint);
            }

            template <>
            inline void create_component(std::shared_ptr<Slider_Constraint_3D_Component> slider_constraint)
            {
                add_slider_constraint(slider_constraint);
            }

            /* template <>
            inline void create_component(std::shared_ptr<Revolute_Joint_2D_Component> revolute_joint)
            {
                create_revolute_joint(revolute_joint);
            }*/

           /* std::shared_ptr< Component > create_component(const rapid_xml::xml_node& data) override
            {
                auto component = make_shared< Rigid_Body_3D_Component >();

                component->shape = ...;
                component->motion_state = ...;
                component->rigid_body = ...;
                component->unique_index = rigid_body_index++;

                rigid_bodies

                return component;
            }*/


        //private:

        //    void detect_collisions()
        //    {
        //        collision_flags.resize(rigid_body_index);

        //        // bucle de manifolds:

        //    }


        };
    }
}