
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
class btGeneric6DofConstraint;
class btTransform;


namespace Engine
{
    using Rigidbody = btRigidBody;
    using GenericConstraint = btGeneric6DofConstraint;
    using DiscreteDynamicWord = btDiscreteDynamicsWorld;
    using Transform = btTransform;

    namespace Components
    {
        class Generic_Constraint_3D_Component : public Component
        {

        private:

            std::shared_ptr<Rigidbody> body_a;
            std::shared_ptr<Rigidbody> body_b;
            std::shared_ptr<GenericConstraint> constraint;
            DiscreteDynamicWord* world;

            // limits
            Vector3f lower_limit_rotation;
            Vector3f upper_limit_rotation;
        
        public:
            Generic_Constraint_3D_Component();
            ~Generic_Constraint_3D_Component();

            void set_world(DiscreteDynamicWord* given_world);
            void set_rotation(Vector3f given_rotation);
            void set_rotation_radians(Vector3f given_rotation);

            void update_limits(Vector3f given_rotation);

            void create_constraint
            (
                std::shared_ptr<Rigid_Body_3D_Component> rb_a,
                std::shared_ptr<Rigid_Body_3D_Component> rb_b,
                Vector3f origin_a,
                Vector3f origin_b
            );

            void set_angular_limits(Vector3f given_lower_limit_rotation, Vector3f given_upper_limit_rotation);
            void set_translation_limits(Vector3f given_lower_limit_translation, Vector3f given_upper_limit_translation);
        };
    }

}
