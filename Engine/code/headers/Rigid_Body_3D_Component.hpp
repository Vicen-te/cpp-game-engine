
// Copyright (c) 2024+ Vicen-te
// This code is released under the MIT License.

#pragma once

// Headers
#include "Component.hpp"
#include "Sphere_3D_Shape.hpp"
#include "Box_3D_Shape.hpp"
#include <memory>
#include <vector>

// Forward Declarations
class btRigidBody;
struct btDefaultMotionState;
class btBoxShape;
class btSphereShape;
class btCollisionShape;
class btDiscreteDynamicsWorld;

namespace Engine
{
    using Rigidbody       = btRigidBody;
    using DefaultMotion   = btDefaultMotionState;
    using BoxShape = btBoxShape;
    using SphereShape = btSphereShape;
    using CollisionShape = btCollisionShape;
    using DiscreteDynamicWord = btDiscreteDynamicsWorld;

    class Entity;

    namespace Components
    {
        class Rigid_Body_3D_Component : public Component
        {

        public:

            enum Type
            {
                Static = 0,
                Kinematic,
                Dynamic,
                Trigger
            };

        private:

            Type type;
            float mass;
            std::shared_ptr<Rigidbody> body;
            std::shared_ptr<CollisionShape> shape;
            std::shared_ptr<DefaultMotion> motion_state;
            std::shared_ptr<Body_3D_Shape> body_shape;
            DiscreteDynamicWord* world;

        private:
            std::shared_ptr<SphereShape> create_sphere(std::shared_ptr<Body_3D_Shape> given_shape);
            std::shared_ptr<BoxShape> create_box(std::shared_ptr<Body_3D_Shape> given_shape);
            void create_collision_shape();

            void set_position_with_body(Vector3f position);

        public:
            Rigid_Body_3D_Component();
            ~Rigid_Body_3D_Component();

            void set_owner(Entity* entity);
            Entity* get_owner();

            void set_world(DiscreteDynamicWord* given_world);

            void set_type(Type given_type);
            void set_mass(float given_mass = 1);
            void update_to_world();

            void create_shape(std::shared_ptr<Body_3D_Shape> given_shape);

            void apply_impulse(Vector3f given_impulse);
            void clear_forces();

            std::tuple< Vector3f, Vector3f> get_transform();
            Vector3f get_position();
            Vector3f get_rotation(); // has gimbal lock
            Vector3f get_precise_rotation();
            Vector3f get_rotation_degrees();
            Vector3f get_precise_rotation_degrees();

            float get_mass();
            void enable_gravity(bool enable);
            void set_always_active(bool enable);

            void set_angular_velocity(Vector3f angular_velocity);
            void set_linear_velocity(Vector3f linear_velocity);

            void set_damping(float linear, float angular);

            void set_collision_flags(int flags);

            // to draw render
            void set_position(Vector3f position);
            void set_rotation_with_current_position(Vector3f rotation);
            void set_rotation_radians(Vector3f rotation);

            void set_transform(Vector3f position, Vector3f rotation);
            void set_transform_radians(Vector3f position, Vector3f rotation);
            void add_transform(Vector3f position, Vector3f rotation);

            std::shared_ptr<Rigidbody> get() const { return body; }
        };
    }

}
