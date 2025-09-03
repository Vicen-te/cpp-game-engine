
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
class btSliderConstraint;
class btTransform;


namespace Engine
{
    using Rigidbody = btRigidBody;
    using SliderConstraint = btSliderConstraint;
    using DiscreteDynamicWord = btDiscreteDynamicsWorld;


    namespace Components
    {
        class Slider_Constraint_3D_Component : public Component
        {

        private:

            std::shared_ptr<Rigidbody> body;
            std::shared_ptr<SliderConstraint> constraint;
            DiscreteDynamicWord* world;

        public:
            Slider_Constraint_3D_Component();
            ~Slider_Constraint_3D_Component();
            void reset();

            void set_forward_axis(btTransform& transform, const Vector3f& forward_axis);

            void set_world(DiscreteDynamicWord* given_world);
            void create_constraint(std::shared_ptr<Rigid_Body_3D_Component> rigid_body, Vector3f plataform_origin, float lower_limit, float upper_limit, Vector3f axis = Vector3f(1,0,0));
            void move(Vector3f force_magnitud);

            bool has_reach_upper_limit_x();
            bool has_reach_lower_limit_x();

            bool has_reach_upper_limit_z();
            bool has_reach_lower_limit_z();

        };
    }

}
