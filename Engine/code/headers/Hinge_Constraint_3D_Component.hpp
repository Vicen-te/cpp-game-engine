
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
#include "Component.hpp"
#include "Rigid_Body_3D_Component.hpp"
#include <memory>

// Forward Declarations
class btRigidBody;
class btHingeConstraint;
class btDiscreteDynamicsWorld;


namespace Engine
{
    using Rigidbody = btRigidBody;
    using HingeConstraint = btHingeConstraint;
    using DiscreteDynamicWord = btDiscreteDynamicsWorld;


    namespace Components
    {
        class Hinge_Constraint_3D_Component : public Component
        {

        private:

            std::shared_ptr<Rigidbody> body_a;
            std::shared_ptr<Rigidbody> body_b;
            std::shared_ptr<HingeConstraint> constraint;
            DiscreteDynamicWord* world;

        public:
            Hinge_Constraint_3D_Component();
            ~Hinge_Constraint_3D_Component();

            void set_world(DiscreteDynamicWord* given_world);
            
            void rotate(float velocity, float motor_impulse);

            void set_limits(float low, float high);
            void set_limits_radians(float low, float high);

            void create_constraint
            (
                std::shared_ptr<Rigid_Body_3D_Component> rigid_body,
                Vector3f given_pivot = Vector3f(0, 0, 0),
                Vector3f given_axis = Vector3f(0, 1, 0)
            );

            void create_constraint
            (
                std::shared_ptr<Rigid_Body_3D_Component> given_body_a,
                std::shared_ptr<Rigid_Body_3D_Component> given_body_b,
                Vector3f given_pivot_a,
                Vector3f given_pivot_b,
                Vector3f given_axis_a,
                Vector3f given_axis_b
            );
        };
    }

}
