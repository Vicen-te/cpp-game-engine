
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
#include "Rigid_Body_2D_Component.hpp"
#include "Body_2D.hpp"

// Forward Declarations
struct b2RevoluteJointDef;
class b2RevoluteJoint;

namespace Engine
{

    namespace Components
    {
        using Joint = b2RevoluteJoint;
        using Joint_Def = b2RevoluteJointDef;

        class Revolute_Joint_2D_Component : public Component
        {
            Joint* joint;
    
            std::shared_ptr<Rigid_Body_2D_Component> rb_a;
            std::shared_ptr<Rigid_Body_2D_Component> rb_b;

            Vector2f anchor_a;
            Vector2f anchor_b;

        public:

            Revolute_Joint_2D_Component
            (
                std::shared_ptr<Rigid_Body_2D_Component> given_rb_a, 
                std::shared_ptr<Rigid_Body_2D_Component> given_rb_b,
                Vector2f given_anchor_a,
                Vector2f given_anchor_b
            );

            ~Revolute_Joint_2D_Component() = default;

            inline const std::shared_ptr<Body_2D> get_body_a() const
            { return rb_a->get_body();  }

            inline const std::shared_ptr<Body_2D> get_body_b() const
            {  return rb_b->get_body(); }

            inline const Vector2f get_anchor_a() const
            { return anchor_a; }

            inline const Vector2f get_anchor_b() const
            { return anchor_b; }

            //void initialize(Body* body_A, Body* body_B);
            void set_joint(Joint* given_joint);

            void enable_limits(bool enable);
            void set_limit_angles(float upper, float lower);
            void set_max_motor_torque(float torque);
            void set_motor_speed(float speed);
            void enable_motor(bool enable);
        };

    }

}
